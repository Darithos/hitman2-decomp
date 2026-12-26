// ZROOM vtable slot 211 -- 0x0044E7D0 -- collect the objects of the (lo, hi) ranges of the node chain at this->+0xAF whose "hidden" flag is clear.
//
//   uint32_t* __thiscall ZROOM_vf211(ZROOM* this, uint32_t* out, uint32_t* limit);       // RET 8, returns the advanced output pointer
//
// Same node chain as ZGROUP_vf165 (tests/lab/chain.h). For each pair, lo and hi are masked with ~7 and, when lo <= hi (unsigned), every 0x70-byte
// object from lo up to and including the last start address <= hi is visited: if limit <= out stop and return out; if bit 28 (0x10000000) of the
// dword at object+0x3C is clear, the object pointer is written to out and out advances by 4. Nodes with b < 2 are skipped by following their link.
//
// Verified in the function lab (tests/lab/ZROOM_vf211.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZROOM_vf211(void* self, void* /*edx*/, void* out, void* limit) {
    uint8_t* node = static_cast<uint8_t*>(rdp(self, 0xAF));
    uint8_t* dst = static_cast<uint8_t*>(out);
    for (;;) {                                               // first node with entries
        if (!node) return dst;
        const uint8_t b = rd<uint8_t>(node, 0x08);
        if (b >= 2) break;
        if (!(b & 1)) return dst;
        node = static_cast<uint8_t*>(rdp(node, 0x0C));
    }
    uint8_t b = rd<uint8_t>(node, 0x08);
    const uint8_t* cur = node + 0x0C + ((b & 1) ? 4 : 0);
    const uint8_t* end = node + 0x0C + 4u * b;
    if (!cur) return dst;
    for (;;) {
        uint32_t lo = rd<uint32_t>(cur, 0) & ~7u;
        const uint32_t hi = rd<uint32_t>(cur, 4) & ~7u;
        cur += 8;
        if (lo <= hi) {
            do {
                if (reinterpret_cast<uintptr_t>(limit) <= reinterpret_cast<uintptr_t>(dst)) return dst;
                if (!(rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(lo)), 0x3C) & 0x10000000u)) {
                    wr<uint32_t>(dst, 0, lo);
                    dst += 4;
                }
                lo += 0x70;
            } while (lo <= hi);
        }
        if (cur == end) {                                    // payload used up: continue with the next node that has entries
            for (;;) {
                if (!(rd<uint8_t>(node, 0x08) & 1)) return dst;
                node = static_cast<uint8_t*>(rdp(node, 0x0C));
                if (!node) return dst;
                b = rd<uint8_t>(node, 0x08);
                if (b < 2) continue;
                cur = node + 0x0C + ((b & 1) ? 4 : 0);
                end = node + 0x0C + 4u * b;
                break;
            }
        }
        if (!cur) return dst;
    }
}

} // namespace h2::impl
