//
// Created by falli on 21-10-25.
//

#include "../include/bloom.h"
#include "../include/hash.h"
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <stdio.h>

static inline void set_bit(uint64_t *arr, size_t i) {
    arr[i>>6] |= (1ULL << (i & 63));
}

static inline int get_bit(const uint64_t *arr, size_t i) {
    return (arr[i>>6] >> (i & 63)) & 1ULL;
}

void bloom_init(BloomFilter *bf, size_t m, size_t k) {
    bf->m = m;
    bf->k = k;
    bf->bit_array = calloc((m + 63) / 64, sizeof(uint64_t));
    if (!bf->bit_array) exit(1);
}

void bloom_free(BloomFilter *bf) {
    free(bf->bit_array);
    bf->bit_array = NULL;
}
int bloom_insert(BloomFilter *bf, uint64_t x){
    if (!bf || !bf->bit_array) return 1;
    for(size_t i = 0; i < bf->k; ++i){
        size_t idx = hash_i(x, i, bf->m);
        fflush(stdout);
        set_bit(bf->bit_array, idx);
    }
    return 0;
}

int bloom_query(const BloomFilter *bf, uint64_t x){
    if (!bf || !bf->bit_array) return 0;
    for(size_t i = 0; i < bf->k; ++i) {
        size_t idx = hash_i(x, i, bf->m);
        int bit = get_bit(bf->bit_array, idx);
        fflush(stdout);
        if (!bit) return 0;
    }
    fflush(stdout);
        return 1;
}