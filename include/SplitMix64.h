//
// Created by falli on 21-10-25.
//

#ifndef SPLITMIX64_H
#define SPLITMIX64_H
#include <stdint.h>


typedef struct {
    uint64_t state;
} RNG;

void rng_seed(RNG *r, uint64_t seed);
uint64_t rng(RNG *r);

#endif //SPLITMIX64_H
