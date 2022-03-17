#include <stdio.h>
#include "battle.h"

void print_state(Battle* b,int ret){
    printf("%d %d %d %d %u\n",ret,b->hp,b->enemy,b->potions,b->turn);
    fflush(stdout);
}

int main(){
    Battle b;
    battle_init(&b);
    char com[32];
    print_state(&b,1);
    while (fgets(com,sizeof(com),stdin)){
        if (com[0]=='q'){break;}
        int ret = battle_turn(&b,com[0]);
        print_state(&b,ret);
    }
    return 0;
}
