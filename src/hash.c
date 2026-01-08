//
// Created by falli on 21-10-25.
//

#include "../include/bloom.h"
#include "../include/SplitMix64.h"

#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>

static uint64_t *a_coeffs = NULL;
static uint64_t *b_coeffs = NULL;
static size_t hash_k = 0;
static size_t hash_m = 0;

void hash(size_t m, size_t k, uint64_t seed) {
    hash_m = m;
    hash_k = k;
    a_coeffs = (uint64_t *)malloc(k * sizeof(uint64_t));
    b_coeffs = (uint64_t *)malloc(k * sizeof(uint64_t));
    if (!a_coeffs || !b_coeffs) {
        free(a_coeffs);
        free(b_coeffs);
        exit(EXIT_FAILURE);
    }

    RNG r;
    rng_seed(&r, seed);

    for (size_t i = 0; i < k; i++) {
        a_coeffs[i] = rng(&r) | 1ULL;
        b_coeffs[i] = rng(&r);
        // printf("hash init: i=%zu, a_coeffs=%llu, b_coeffs=%llu\n", i, a_coeffs[i], b_coeffs[i]);
        fflush(stdout);
    }
}

size_t hash_i(uint64_t x, size_t i, size_t m) {
    if (i >= hash_k) return 0;
    uint64_t y = a_coeffs[i] * x + b_coeffs[i];
    //size_t idx = y % m;
    //printf("hash_i: x=%llu, i=%zu, a_coeffs[%zu]=%llu, b_coeffs[%zu]=%llu, idx=%zu\n",
    //    x, i, i, a_coeffs[i], i, b_coeffs[i], idx);
    fflush(stdout);
    return (y % m);

}

void hash_free(void) {
    free(a_coeffs);
    free(b_coeffs);
    a_coeffs = NULL;
    b_coeffs = NULL;
    hash_k = 0;
    hash_m = 0;
}
