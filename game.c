#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <sys/wait.h>
#include <sys/socket.h>
#include <sys/un.h>
#include "guard.h"
#include "battle.h"

/*
    The monitor is another process, and thus has another address space.
    Rather than have both processes read/write the same block of memory
    we can communicate the operation we want to do over a pipe.
    We need 2 pipes since each one only goes in one direction.
*/
static Battle b;
static GuardedInt hp;

// Returns 2 fds (read, write), and the pid if we started the monitor.
int start_monitor(const char* path,int* fds,pid_t* pid){
    int to[2], from[2];
    if (pipe(to) != 0){return 0;}
    if (pipe(from) != 0){close(to[0]); close(to[1]); return 0;}
    *pid = fork();
    if (*pid == 0){
        if (dup2(to[0],STDIN_FILENO)<0 || dup2(from[1],STDOUT_FILENO)<0){_exit(1);}
        close(to[0]); close(to[1]); close(from[0]); close(from[1]);
        execl(path,"monitor",(char*)NULL);
        _exit(1);
    }
    close(to[0]); close(from[1]);
    if (*pid < 0){close(to[1]); close(from[0]); return 0;}
    fds[0] = from[0]; fds[1] = to[1];
    return 1;
}

int connect_monitor(const char* path,int* fds){
    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    if (strlen(path) >= sizeof(addr.sun_path)){return 0;}
    strcpy(addr.sun_path,path);
    int sock = socket(AF_UNIX,SOCK_STREAM,0);
    if (sock < 0){return 0;}
    if (connect(sock,(struct sockaddr*)&addr,sizeof(addr)) != 0){
        perror("connect"); close(sock); return 0;
    }
    // we want a FILE for each direction, so use 2 fds to the same socket.
    int wr = dup(sock);
    if (wr < 0){close(sock); return 0;}
    fds[0] = sock; fds[1] = wr;
    return 1;
}

int main(int argc,char** argv){
    int fds[2];
    pid_t pid = -1;
    if (argc == 3 && !strcmp(argv[1],"--connect")){
        if (!connect_monitor(argv[2],fds)){return 1;}
    } else {
        if (argc > 2 || !start_monitor(argc>1?argv[1]:"./monitor",fds,&pid)){return 1;}
    }
    signal(SIGPIPE,SIG_IGN);
    FILE* out = fdopen(fds[1],"w");
    FILE* in = fdopen(fds[0],"r");
    if (!out || !in){
        if (out){fclose(out);} else {close(fds[1]);}
        if (in){fclose(in);} else {close(fds[0]);}
        if (pid > 0){waitpid(pid,NULL,0);}
        return 1;
    }

    // for testing our own game. We can get the address without having
    // to go about finding it every time we compile the game.
    if (getenv("GAME_ADDR")){
        printf("hp=%p enc=%p\n",(void*)&b.hp,(void*)&hp.enc);
    }
    int ret;
    char com[32];
    int status = 0;
    while (1){
        if (fscanf(in,"%d %d %d %d %u",&ret,&b.hp,&b.enemy,&b.potions,&b.turn)!=5){
            fprintf(stderr,"Lost connection to monitor\n"); status=1; break;
        }
        guard_set(&hp,b.hp);
        if (ret < 0){printf("State rejected (%d)\n",ret);}
        printf("Health: %d  Enemy: %d  Potions: %d\n",b.hp,b.enemy,b.potions);
        if (b.hp <= 0 || b.enemy <= 0){break;}
        printf("a(ttack), h(eal), q(uit): "); fflush(stdout);
        if (!fgets(com,sizeof(com),stdin) || com[0]=='q'){break;}
        // don't consume a turn if the local value doesn't even pass the guard.
        int32_t val;
        if (!guard_get(&hp,&val) || val != b.hp){
            printf("Health value changed\n");
            b.hp = -1; // the monitor will give us back the actual state
        }
        if (fprintf(out,"%c %u %d %d %d\n",com[0],b.turn,b.hp,b.enemy,b.potions)<0 || fflush(out)!=0){
            status=1; break;
        }
    }
    fclose(out); fclose(in);
    if (pid > 0){waitpid(pid,NULL,0);}
    return status;
}
