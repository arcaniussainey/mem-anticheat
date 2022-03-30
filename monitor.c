#define _POSIX_C_SOURCE 200809L
#include <stdio.h>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <sys/stat.h>
#include <signal.h>
#include <string.h>
#include "battle.h"

void print_state(FILE* out,Battle* b,int ret){
    fprintf(out,"%d %d %d %d %u\n",ret,b->hp,b->enemy,b->potions,b->turn);
    fflush(out);
}

/*
    We don't take the health etc; as input to the simulation. We compare
    it against our values. In the case they aren't equal we can simply
    give the player back the actual state, without doing the operation.

    com turn hp enemy potions
    a   0    100 60    2

    An old copy of a valid state isn't necessarily valid now (hence turn).
*/
int monitor(FILE* in,FILE* out){
    Battle b;
    battle_init(&b);
    char line[128];
    print_state(out,&b,1);
    while (fgets(line,sizeof(line),in)){
        if (!strchr(line,'\n')){
            int ch;
            while ((ch=fgetc(in))!='\n' && ch!=EOF){}
            print_state(out,&b,-2);
            continue;
        }
        if (!strcmp(line,"q\n")){break;}
        char com, extra;
        unsigned int turn;
        int hp,e,p;
        // limit the numeric conversions (our values are quite small)
        if (sscanf(line," %c %8u %8d %8d %8d %c",&com,&turn,&hp,&e,&p,&extra)!=5){
            print_state(out,&b,-2); continue;
        }
        if (turn != b.turn || hp != b.hp || e != b.enemy || p != b.potions){
            print_state(out,&b,-1); continue;
        }
        print_state(out,&b,battle_turn(&b,com));
    }
    return 0;
}


// same protocol, but the 2 programs need not have been started together.
int main(int argc,char** argv){
    if (argc == 1){return monitor(stdin,stdout);}
    if (argc != 3 || strcmp(argv[1],"--socket")){return 1;}
    struct sockaddr_un addr = {0};
    addr.sun_family = AF_UNIX;
    if (strlen(argv[2]) >= sizeof(addr.sun_path)){return 1;}
    strcpy(addr.sun_path,argv[2]);
    int sock = socket(AF_UNIX,SOCK_STREAM,0);
    if (sock < 0){return 1;}
    mode_t prev = umask(0077);
    int ret = bind(sock,(struct sockaddr*)&addr,sizeof(addr));
    umask(prev);
    // don't unlink something which wasn't ours to begin with
    if (ret != 0){perror("bind"); close(sock); return 1;}
    if (listen(sock,1) != 0){unlink(addr.sun_path); close(sock); return 1;}
    int fd = accept(sock,NULL,NULL);
    close(sock);
    unlink(addr.sun_path); // only handling one game
    if (fd < 0){return 1;}
    int wr = dup(fd);
    if (wr < 0){close(fd); return 1;}
    FILE* in = fdopen(fd,"r");
    FILE* out = fdopen(wr,"w");
    if (!in || !out){
        if (in){fclose(in);} else {close(fd);}
        if (out){fclose(out);} else {close(wr);}
        return 1;
    }
    signal(SIGPIPE,SIG_IGN);
    ret = monitor(in,out);
    fclose(in); fclose(out);
    return ret;
}
