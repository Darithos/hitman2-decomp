// Mock "range chain" for the lab tests of ZGROUP_vf165 and ZROOM_vf211 / vf216 / vf217.
//
// Node layout (as the originals walk it): +0x08 byte b = number of payload dwords, +0x0C.. payload. If b is odd the first payload dword is a
// link to the next node and the entries start at +0x10; if b is even there is no link and the chain ends at this node. Entries are (lo, hi) dword
// pairs, so b = 2 * pairs + (link ? 1 : 0). A node with b < 2 has no entries (b == 1: link only, b == 0: end).
#pragma once
#include "lab.h"

namespace lab {

struct RangeChain {
    enum { kNodes = 5, kSize = 0x40 };
    alignas(16) uint8_t node[kNodes][kSize];
    int pairs[kNodes] = {};
    int used = 0;

    // Fill with random bytes and build a chain of 1..kNodes nodes (acyclic). Returns the head pointer value to store (0 = no chain).
    uint32_t build(Rng& r) {
        fill(r, node, sizeof node);
        used = 1 + (int)r.below(kNodes);
        for (int i = 0; i < used; ++i) {
            const int p = (r.below(6) == 0) ? 0 : (int)r.below(5);            // 0..4 entry pairs; empty nodes are common enough to be skipped
            const bool last = (i == used - 1);
            const bool link = last ? (r.below(8) == 0) : (r.below(10) != 0);  // mostly linked; sometimes a broken chain / a link that is null
            pairs[i] = p;
            node[i][8] = (uint8_t)(2 * p + (link ? 1 : 0));
            if (link) put32(node[i], 0xC, last ? 0u : (uint32_t)(uintptr_t)node[i + 1]);
        }
        return (r.below(10) == 0) ? 0u : (uint32_t)(uintptr_t)node[0];
    }
    // Address of the first dword of entry pair k of node i.
    uint8_t* entry(int i, int k) { return node[i] + 0xC + ((node[i][8] & 1) ? 4 : 0) + 8 * k; }
};

} // namespace lab
