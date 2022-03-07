#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>
#include "guard.h"

/*
There are 2 different types of memory I want to consider here: memory we need to modify, and memory we expect to be static.

    1) GuardedInt: a value which never sits in memory as itself.

        A memory scanner finds health by searching for 100, getting
        a few thousand hits, changing the value in game, then searching
        those hits for the new number. Repeat until one address is left.

        If we store (value XOR key), and pick a NEW key every time the
        value is written, there is nothing to find. The stored word looks
        random, and it changes even when the real value doesn't.

            value:   00000000 00000000 00000000 01100100   (100)
            key:     10110001 01001110 00010010 11100111
            ==========================================
            stored:  10110001 01001110 00010010 10000011

        We also keep a check word derived from the stored word and key.
        Writing to the stored word directly (which is what a scanner
        that "freezes" an address does) leaves the check stale, and
        we notice on the next read.

        Notably the key lives right next to the value, so someone
        who has reversed our binary can defeat this. It's meant to make
        casual tampering expensive, not to be a vault.

    2) Region: a checksum over a block of memory we expect to be constant.
*/
static uint32_t rng_state = 0x2545F491;

// xorshift32. Not cryptographically secure, and the key is in memory anyways.
uint32_t next_key(){
    rng_state ^= rng_state << 13;
    rng_state ^= rng_state >> 17;
    rng_state ^= rng_state << 5;
    return rng_state;
}

uint32_t compute_check(uint32_t enc, uint32_t key){
    uint32_t rot = (enc << 7) | (enc >> 25); // rotate, so flipping invert 1 bit of enc moves it somewhere else
    return rot ^ (key * 2654435761u) ^ 0xA5A5A5A5;
}


void guard_set(GuardedInt* g, int32_t val){
    uint32_t key = next_key();

    g->key = key;
    g->enc = (uint32_t)val ^ key;
    g->check = compute_check(g->enc, g->key);
}

// returns 1 on success (writes to out), else 0
int guard_get(GuardedInt* g, int32_t* out){
    if (g->check != compute_check(g->enc, g->key)){return 0;}

    *out = (int32_t)(g->enc ^ g->key);
    return 1;
}


/*
    We shouldn't be doing arithmetic on enc itself, as XOR doesn't
    preserve addition. Get the value, do the operation, and store it again.
    Return -1 if the result can't be represented by an int32.
*/
int guard_add(GuardedInt* g, int32_t amnt){
    int32_t val;
    if (!guard_get(g, &val)){return 0;}
    int64_t ret = (int64_t)val + amnt;
    if (ret > INT32_MAX || ret < INT32_MIN){return -1;}
    guard_set(g, (int32_t)ret);
    return 1;
}

// return the same values as guard_add. We don't want to change g if it fails.
int guard_mul(GuardedInt* g, int32_t amnt){
    int32_t val;
    if (!guard_get(g,&val)){return 0;}
    int64_t ret = (int64_t)val * amnt;
    if (ret > INT32_MAX || ret < INT32_MIN){return -1;}
    guard_set(g,(int32_t)ret);
    return 1;
}

// FNV-1a, a byte at a time. Nothing fancy, we just want any change to move the hash
uint32_t fnv1a(unsigned char* data, size_t len){
    uint32_t h = 2166136261u;

    for (size_t i = 0; i < len; i++){
        h ^= data[i];
        h *= 16777619u;
    }

    return h;
}

void region_init(Region* r, unsigned char* base, size_t len){
    r->base = base;
    r->len = len;
    r->baseline = fnv1a(base, len);
}

int region_verify(Region* r){
    return fnv1a(r->base, r->len) == r->baseline;
}


/*
    If we have more than one region we want to know WHICH region changed,
    rather than just being told that one of them did. Return the index of
    the first one that fails or n if none did.
*/
size_t verify_regions(Region* regions, size_t n){
    for (size_t i=0; i<n; i++){
        if (!region_verify(&regions[i])){return i;}
    }
    return n;
}

// what a naive scanner does: look through our memory for a 32 bit value
int scan_for_value(void* mem, size_t len, int32_t target){
    int hits = 0;
    unsigned char* bytes = (unsigned char*)mem;

    for (size_t i = 0; i + sizeof(int32_t) <= len; i++){
        int32_t v;
        memcpy(&v, bytes + i, sizeof(v));
        if (v == target){hits++;}
    }

    return hits;
}


