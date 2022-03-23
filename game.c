#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <string.h>
#include <sys/wait.h>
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

int main(int argc,char** argv){
    int to[2], from[2];
    if (pipe(to) != 0){return 1;}
    if (pipe(from) != 0){close(to[0]); close(to[1]); return 1;}
    pid_t pid = fork();
    if (pid == 0){
        if (dup2(to[0],STDIN_FILENO)<0 || dup2(from[1],STDOUT_FILENO)<0){_exit(1);}
        close(to[0]); close(to[1]); close(from[0]); close(from[1]);
        execl(argc>1?argv[1]:"./monitor","monitor",(char*)NULL);
        _exit(1);
    }
    close(to[0]); close(from[1]);
    if (pid < 0){close(to[1]); close(from[0]); return 1;}
    signal(SIGPIPE,SIG_IGN);
    FILE* out = fdopen(to[1],"w");
    FILE* in = fdopen(from[0],"r");
    if (!out || !in){
        if (out){fclose(out);} else {close(to[1]);}
        if (in){fclose(in);} else {close(from[0]);}
        waitpid(pid,NULL,0); return 1;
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
    waitpid(pid,NULL,0);
    return status;
}
