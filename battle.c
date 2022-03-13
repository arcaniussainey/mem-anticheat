#include "battle.h"

void battle_init(Battle* b){
    b->hp = 100;
    b->enemy = 60;
    b->potions = 2;
    b->turn = 0;
}

/*
    The action is all we need to represent a turn. Given the same state
    and the same action we should end up with the same subsequent state.
    Could pass the amount of damage as an argument, but then we'd have
    to determine which values are valid coming from the player.
*/
int battle_turn(Battle* b,char com){
    if (b->hp <= 0 || b->enemy <= 0){return 0;}
    switch (com){
        case 'a':
            b->enemy -= 10;
            if (b->enemy < 0){b->enemy = 0;}
            break;
        case 'h':
            if (b->potions == 0 || b->hp == 100){return 0;}
            b->potions--;
            b->hp += 25;
            if (b->hp > 100){b->hp = 100;}
            break;
        default: return 0;
    }
    if (b->enemy > 0){
        b->hp -= 8;
        if (b->hp < 0){b->hp = 0;}
    }
    b->turn++;
    return 1;
}
