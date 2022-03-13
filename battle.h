#ifndef BATTLE_H
#define BATTLE_H
#include <stdint.h>

typedef struct {
    int32_t hp;
    int32_t enemy;
    int32_t potions;
    unsigned int turn;
} Battle;

void battle_init(Battle* b);
int battle_turn(Battle* b,char com);
#endif
