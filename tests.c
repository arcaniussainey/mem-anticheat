#include <assert.h>
#include <string.h>
#include "guard.h"

int main(){
    GuardedInt g;
    int32_t val = 0;
    guard_set(&g, -10);
    assert(guard_get(&g,&val) && val == -10);
    assert(guard_mul(&g,-2) == 1);
    assert(guard_add(&g,4) == 1);
    assert(guard_get(&g,&val) && val == 24);
    guard_set(&g,INT32_MAX);
    GuardedInt prev = g;
    assert(guard_add(&g,1) == -1);
    assert(guard_mul(&g,2) == -1);
    assert(memcmp(&prev,&g,sizeof(g)) == 0);
    // check every bit individually, including the check itself
    for (size_t i=0; i<sizeof(g)*8; i++){
        g = prev;
        ((unsigned char*)&g)[i/8] ^= 1u << (i%8);
        assert(!guard_get(&g,&val));
    }
    unsigned char bytes[8] = {0};
    Region r[2];
    region_init(r,bytes,4);
    region_init(r+1,bytes+4,4);
    assert(verify_regions(r,2) == 2);
    bytes[7] = 1;
    assert(verify_regions(r,2) == 1);
    return 0;
}
