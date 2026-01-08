//
// Created by falli on 21-10-25.
//

#include "../include/SplitMix64.h"

#include <stdint.h>
#include <stdio.h>

// Pseudo random number generator using SplitMix64 algorithm
// https://rosettacode.org/wiki/Pseudo-random_numbers/Splitmix64
void rng_seed(RNG *r, uint64_t seed) {
    if (!r) return;
    r->state = seed ? seed: 0x853c49e6748fea9bULL;
}

uint64_t rng(RNG *r) {
    if (!r) return 0;
    uint64_t z = (r->state += 0x9e3779b97f4a7c15ULL); //Adds constant
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL; // XOR
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}
