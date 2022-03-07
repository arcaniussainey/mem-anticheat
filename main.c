#include <stdio.h>
#include "guard.h"

int main(){
    GuardedInt health;
    guard_set(&health, 100);

    int32_t out = -1;
    int ok = guard_get(&health, &out);
    printf("read back: %d (ok=%d)\n", out, ok);

    printf("scanner hits for 100 in our struct: %d\n", scan_for_value(&health, sizeof(health), 100));

    guard_add(&health, -10);
    guard_get(&health, &out);
    printf("after subtracting 10: %d\n",out);
    guard_set(&health,100);

    // the same value written twice should look different in memory
    uint32_t before = health.enc;
    guard_set(&health, 100);
    printf("stored word changed on rewrite: %s\n", before != health.enc ? "yes" : "no");

    // pretend to be a cheat that froze the stored word at some other number
    health.enc = 0xDEADBEEF;
    printf("after tamper, guard_get ok=%d\n", guard_get(&health, &out));


    unsigned char config[64];
    for (int i = 0; i < 64; i++){config[i] = (unsigned char)(i * 3);}

    Region r;
    region_init(&r, config, sizeof(config));
    printf("\nregion intact: %d\n", region_verify(&r));

    config[10] ^= 0x01; // one bit
    printf("region intact after 1 bit flip: %d\n", region_verify(&r));

    Region regions[2];
    region_init(&regions[0],config,32);
    region_init(&regions[1],config+32,32);
    config[40] ^= 1;
    printf("region which changed: %zu\n", verify_regions(regions,2));

    // we should probably run region_verify on a timer with some jitter,
    // otherwise a cheat can learn when we check and restore bytes just before.
    return 0;
}
