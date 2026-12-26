// ZROOM vtable slot 216 -- 0x0044F110 -- copy all (lo, hi) range pairs of the node chain at this->+0xAB into a caller buffer, masking the low 3 bits.
//
//   uint32_t* __thiscall ZROOM_vf216(ZROOM* this, uint32_t* out, uint32_t* limit);       // RET 8, returns the advanced output pointer
//
// Same node chain as ZGROUP_vf165 (tests/lab/chain.h) but every pair is copied: for each pair, if limit <= out stop and return out, else write
// (lo & ~7, hi & ~7) and advance by 8 bytes. Nodes with b < 2 are skipped by following their link. The pair is read completely before anything is
// written. ZROOM_vf217 is the same code for the chain at +0xA7. Verified in the function lab (tests/lab/ZROOM_vf216.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZROOM_vf216(void* self, void* /*edx*/, void* out, void* limit) {
    uint8_t* node = static_cast<uint8_t*>(rdp(self, 0xAB));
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
        uint32_t lo = rd<uint32_t>(cur, 0);
        uint32_t hi = rd<uint32_t>(cur, 4);
        cur += 8;
        lo &= ~7u;
        if (reinterpret_cast<uintptr_t>(limit) <= reinterpret_cast<uintptr_t>(dst)) return dst;
        wr<uint32_t>(dst, 0, lo);
        dst += 4;
        hi &= ~7u;
        wr<uint32_t>(dst, 0, hi);
        dst += 4;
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
