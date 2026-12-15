//
// Created by Stanes Isaac on 12-12-2026.
//

#ifndef RUBIKSCUBE_PERMUTATIONINDEXER_H
#define RUBIKSCUBE_PERMUTATIONINDEXER_H

#include <array>
#include <bit>
#include <cstdint>
#include "combinatorics.h"

//  It would Rank K distinct values taken from 0..N-1.
//  corners:  PermutationIndexer<8>       -> 0 .. 40319
//  7 edges:  PermutationIndexer<12, 7>   -> 0 .. 3991679
template <size_t N, size_t K = N>
class PermutationIndexer {
public:
    uint32_t rank(const std::array<uint8_t, K>& perm) const {
        uint32_t index = 0;
        uint32_t seen = 0;                       // bit v set = value v already appeared
        for (size_t i = 0; i < K; i++) {
            uint32_t smallerSeen = std::popcount(seen & ((1u << perm[i]) - 1));
            uint32_t digit = perm[i] - smallerSeen;          // Lehmer digit
            index += digit * pick(N - 1 - i, K - 1 - i);     // its weight
            seen |= 1u << perm[i];
        }
        return index;
    }

    std::array<uint8_t, K> unrank(uint32_t index) const {
        std::array<uint8_t, K> perm{};
        uint32_t seen = 0;
        for (size_t i = 0; i < K; i++) {
            uint32_t weight = pick(N - 1 - i, K - 1 - i);
            uint32_t digit = index / weight;     // recover the Lehmer digit
            index %= weight;
            for (uint8_t v = 0; v < N; v++) {    // take the digit-th value not used yet
                if (seen >> v & 1) continue;
                if (digit-- == 0) { perm[i] = v; seen |= 1u << v; break; }
            }
        }
        return perm;
    }
};

#endif