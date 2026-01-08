//
// Created by falli on 21-10-25.
//

#ifndef BLOOM_H
#define BLOOM_H
#include <stdint.h>
#include <stddef.h>

typedef struct {
    size_t m;
    size_t k;
    uint64_t *bit_array;
} BloomFilter;

void bloom_init(BloomFilter *bf, size_t m, size_t k);
void bloom_free(BloomFilter *bf);
int  bloom_insert(BloomFilter *bf, uint64_t x);
int  bloom_query(const BloomFilter *bf, uint64_t x);

#endif //BLOOM_H
