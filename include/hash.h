//
// Created by falli on 21-10-25.
//

#ifndef HASH_H
#define HASH_H

#include <stdint.h>
#include <stddef.h>

void hash(size_t m, size_t k, uint64_t seed);
void hash_free(void);
size_t hash_i(uint64_t x, size_t i, size_t m);

#endif //HASH_H
