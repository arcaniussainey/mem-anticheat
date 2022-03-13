#include <stdio.h>
#include "guard.h"

/*
    For the sake of actually using the guard, we have a game with 2
    participants. The user has 100 health, the other has 60.
    We alternate turns (there isn't much of a game here yet).
*/
int main(){
    GuardedInt hp, enemy;
    guard_set(&hp,100);
    guard_set(&enemy,60);
    int32_t h,e;
    char com[32];
    while (guard_get(&hp,&h) && guard_get(&enemy,&e)){
        printf("Health: %d  Enemy: %d\n",h,e);
        if (h <= 0 || e <= 0){break;}
        printf("a(ttack), q(uit): "); fflush(stdout);
        if (!fgets(com,sizeof(com),stdin) || com[0]=='q'){break;}
        if (com[0]=='a'){
            guard_add(&enemy,-10);
            if (e > 10){guard_add(&hp,-8);}
        }
    }
    return 0;
}
