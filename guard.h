#ifndef GUARD_H
#define GUARD_H
#include <stdint.h>
#include <stddef.h>

typedef struct {
    uint32_t enc;
    uint32_t key;
    uint32_t check;
} GuardedInt;

typedef struct {
    unsigned char* base;
    size_t len;
    uint32_t baseline;
} Region;


void guard_set(GuardedInt* g, int32_t val);
int guard_get(GuardedInt* g, int32_t* out);
int guard_add(GuardedInt* g, int32_t amnt);
int guard_mul(GuardedInt* g, int32_t amnt);
void region_init(Region* r, unsigned char* base, size_t len);
int region_verify(Region* r);
size_t verify_regions(Region* regions, size_t n);
int scan_for_value(void* mem, size_t len, int32_t target);
#endif
