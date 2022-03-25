#include <assert.h>
#include "battle.h"

int main(){
    Battle b;
    battle_init(&b);
    assert(!battle_turn(&b,'h'));
    assert(b.turn == 0 && b.potions == 2);
    assert(battle_turn(&b,'a'));
    assert(b.hp == 92 && b.enemy == 50);
    assert(battle_turn(&b,'h'));
    assert(b.hp == 92 && b.potions == 1);
    for (int i=0; i<5; i++){assert(battle_turn(&b,'a'));}
    assert(b.enemy == 0 && b.hp == 60 && b.turn == 7);
    assert(!battle_turn(&b,'a'));
    return 0;
}
