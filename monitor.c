#include <stdio.h>
#include <string.h>
#include "battle.h"

void print_state(Battle* b,int ret){
    printf("%d %d %d %d %u\n",ret,b->hp,b->enemy,b->potions,b->turn);
    fflush(stdout);
}

/*
    We don't take the health etc; as input to the simulation. We compare
    it against our values. In the case they aren't equal we can simply
    give the player back the actual state, without doing the operation.

    com turn hp enemy potions
    a   0    100 60    2

    An old copy of a valid state isn't necessarily valid now (hence turn).
*/
int main(){
    Battle b;
    battle_init(&b);
    char line[128];
    print_state(&b,1);
    while (fgets(line,sizeof(line),stdin)){
        if (!strchr(line,'\n')){
            int ch;
            while ((ch=getchar())!='\n' && ch!=EOF){}
            print_state(&b,-2);
            continue;
        }
        if (!strcmp(line,"q\n")){break;}
        char com, extra;
        unsigned int turn;
        int hp,e,p;
        // limit the numeric conversions (our values are quite small)
        if (sscanf(line," %c %8u %8d %8d %8d %c",&com,&turn,&hp,&e,&p,&extra)!=5){
            print_state(&b,-2); continue;
        }
        if (turn != b.turn || hp != b.hp || e != b.enemy || p != b.potions){
            print_state(&b,-1); continue;
        }
        print_state(&b,battle_turn(&b,com));
    }
    return 0;
}
