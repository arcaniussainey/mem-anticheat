#include <stdio.h>
#include "guard.h"
#include "battle.h"

int main(){
    Battle b;
    battle_init(&b);
    GuardedInt hp;
    guard_set(&hp,b.hp);
    char com[32];
    while (guard_get(&hp,&b.hp)){
        printf("Health: %d  Enemy: %d  Potions: %d\n",b.hp,b.enemy,b.potions);
        if (b.hp <= 0 || b.enemy <= 0){break;}
        printf("a(ttack), h(eal), q(uit): "); fflush(stdout);
        if (!fgets(com,sizeof(com),stdin) || com[0]=='q'){break;}
        if (battle_turn(&b,com[0])){guard_set(&hp,b.hp);}
    }
    return 0;
}
