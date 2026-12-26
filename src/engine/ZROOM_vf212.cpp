// ZROOM vtable slot 212 -- 0x0044E890 -- collect the room's shapes: walk the segment list at this->0xAF and append every item pointer that passes the flag test to a caller's array.
//
//   uint32_t* __thiscall ZROOM_vf212(ZROOM* this, uint32_t* out, uint32_t* outEnd);   // RET 8; EAX = the advanced output pointer (the new `out`)
//
// A segment node (pointed to by this->0xAF, then by node->0x0C) is { +8: byte n; then dwords from +0xC: [next node, ONLY when n is odd] followed by (first, last) pairs }:
//   n < 2          : no pairs; if n is odd the walk continues with node = node->0x0C (null ends it), if n is even it ends;
//   n >= 2         : pairs start at node+0xC (n even) or node+0x10 (n odd) and end at node+0xC+4n; each pair is a run of 0x70-byte items first..last (both &~7, last INCLUSIVE,
//                    skipped when first > last, unsigned); when the pairs are used up the walk continues with the next node only if n is odd (else it ends).
// For every item p of a run: if (out >= outEnd) return out;  q = p;  if (p->0x3C & 0x40000000) q = callThis(0x005BF250, p);  if (!(q->0x3C & 0x10004000)) { *out++ = p; }
// Every exit returns the current `out` (EAX = the output pointer, also when nothing was written). Memory (node bytes, pairs, item flags) is read fresh at each use
// (0x005BF250 is called between reads); the pair cursor and the end of the pair area are kept in registers/stack across the item loop like the original.
// Verified in the function lab (tests/lab/ZROOM_vf212.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
inline const void* A(uint32_t a) { return reinterpret_cast<const void*>(static_cast<uintptr_t>(a)); }
inline void* W(uint32_t a) { return reinterpret_cast<void*>(static_cast<uintptr_t>(a)); }
} // namespace

uint32_t* __fastcall ZROOM_vf212(void* self, void* /*edx*/, uint32_t* out, uint32_t* outEnd) {
    uint32_t cur = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
    const uint32_t end = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(outEnd));
    uint32_t node = rd<uint32_t>(self, 0xAF);
    if (node == 0) return out;

    // 0x0044E8A5..0x0044E8C6: skip nodes that carry no pairs (n < 2) while their "odd" bit says a next node follows
    uint8_t n;
    for (;;) {
        n = rd<uint8_t>(A(node), 8);
        if (n >= 2) break;
        if ((n & 1) == 0) return reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(cur));
        node = rd<uint32_t>(A(node), 0xC);
        if (node == 0) return reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(cur));
    }

    // 0x0044E8C9..: node != 0 and n >= 2 (the original re-reads the count byte here)
    n = rd<uint8_t>(A(node), 8);
    uint32_t pos = node + 0xC;
    if (n & 1) pos += 4;
    uint32_t limit = node + 0xC + static_cast<uint32_t>(n) * 4u;
    if (pos == 0) return reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(cur));

    for (;;) {
        // 0x0044E8F1: one (first, last) pair
        uint32_t item = rd<uint32_t>(A(pos), 0) & 0xFFFFFFF8u;
        const uint32_t last = rd<uint32_t>(A(pos), 4) & 0xFFFFFFF8u;
        pos += 8;
        if (!(item > last)) {
            do {
                if (end <= cur) return reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(cur));
                uint32_t q = item;
                if (rd<uint32_t>(A(item), 0x3C) & 0x40000000u) q = h2::callThis<uint32_t>(0x005BF250, A(item));
                if (!(rd<uint32_t>(A(q), 0x3C) & 0x10004000u)) {
                    wr<uint32_t>(W(cur), 0, item);
                    cur += 4;
                }
                item += 0x70;
            } while (item <= last);
        }
        // 0x0044E949: pair area used up -> next node (only an odd count has a next node)
        if (pos == limit) {
            for (;;) {
                if (!(rd<uint8_t>(A(node), 8) & 1)) return reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(cur));
                node = rd<uint32_t>(A(node), 0xC);
                if (node == 0) return reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(cur));
                n = rd<uint8_t>(A(node), 8);
                if (n >= 2) break;
            }
            pos = node + 0xC;
            if (n & 1) pos += 4;
            limit = node + 0xC + static_cast<uint32_t>(n) * 4u;
        }
        if (pos == 0) return reinterpret_cast<uint32_t*>(static_cast<uintptr_t>(cur));
    }
}

} // namespace h2::impl
