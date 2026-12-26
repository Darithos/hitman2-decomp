// ZGROUP vtable slot 165 -- 0x004416D0 -- collect (lo, hi) range pairs of kind 2 from the node chain at this->+0x48 into a caller buffer.
//
//   uint32_t* __thiscall ZGROUP_vf165(ZGROUP* this, uint32_t* out, uint32_t* limit);     // RET 8, returns the advanced output pointer
//
// Node chain: +0x08 byte b = payload dword count, payload from +0x0C; b odd = the first payload dword links to the next node and the entries
// start at +0x10 (see tests/lab/chain.h). Entries are pairs (lo, hi) of dwords. For each pair whose hi has (hi & 7) == 2: if limit <= out
// stop and return out; otherwise write (lo & ~7, hi & ~7) and advance by 8 bytes. Nodes with b < 2 are skipped by following their link
// (stop at a node without link or a null link). Returns the output pointer where the walk ended.
//
// Verified in the function lab (tests/lab/ZGROUP_vf165.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZGROUP_vf165(void* self, void* /*edx*/, void* out, void* limit) {
    uint8_t* node = static_cast<uint8_t*>(rdp(self, 0x48));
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
        const uint32_t hi = rd<uint32_t>(cur, 4);
        cur += 8;
        lo &= ~7u;
        if ((hi & 7) == 2) {
            if (reinterpret_cast<uintptr_t>(limit) <= reinterpret_cast<uintptr_t>(dst)) return dst;
            wr<uint32_t>(dst, 0, lo);
            dst += 4;
            wr<uint32_t>(dst, 0, hi & ~7u);
            dst += 4;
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
