#ifndef RNG_H
#define RNG_H

#include <stdint.h>

static inline uint32_t rng_next(uint32_t *s) {
    uint32_t x = *s;
    x ^= x << 13; x ^= x >> 17; x ^= x << 5;
    return *s = x;
}
static inline uint32_t rng_seed(uint32_t seed) {
    uint32_t z = seed + 0x9E3779B9u;
    z = (z ^ (z >> 16)) * 0x85EBCA6Bu;
    z = (z ^ (z >> 13)) * 0xC2B2AE35u;
    return (z ^ (z >> 16)) | 1u;
}
static inline int rng_below(uint32_t *s, int n) { return rng_next(s) % n; }

static inline int rng_chance(uint32_t *s, int permille) {
    return (int)(rng_next(s) % 1000) < permille;
}

#endif // RNG_H
