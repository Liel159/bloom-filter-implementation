cmake_minimum_required(VERSION 3.30)
project(Bloom_Filter_1)

set(CMAKE_CXX_STANDARD 20)

add_executable(Bloom_Filter_1
        include/SplitMix64.h
        src/SplitMix64.c
        src/hash.c
        include/hash.h
        src/main.c
        src/bloom.c
        include/bloom.h
)
