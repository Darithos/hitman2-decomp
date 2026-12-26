// FUN_005c85c0 -- 0x005C85C0 -- octreecompiled.cpp: recursive box query over a compiled octree node. `query` holds the callback (+0x04, called with ECX = an item's
// first dword and EDX = query, no stack argument), the child-record table (+0x0C, 6-byte records: word flags (bits 0..2 octant, 3..14 item count, 15 = last
// sibling), word first child, word first item), the item table (+0x10, 16-byte records: dword, then six words min x/y/z at +4/+6/+8 and max x/y/z at
// +0x0A/+0x0C/+0x0E) and the query box as ints (min +0x14/+0x18/+0x1C, max +0x20/+0x24/+0x28). The node's own items (count = (node[0] >> 3) & 0xFFF, from
// item node[2]) are tested against the box and reported through the callback; then each child record of node[1] (until the one with bit 15) gets its cube
// (centre = (x, y, z) +- half, half = size / 2, size = 0x10000 >> (depth + 1)): a cube outside the box is skipped, a cube partly inside recurses with
// FUN_005c85c0(child, query, depth + 1, cx, cy, cz), a cube fully inside reports all its items and runs 0x005C8810(record, query) (thiscall RET 4) over
// its child chain.
//
//   uint32_t __thiscall FUN_005c85c0(const uint16_t* node, void* query, int depth, int x, int y, int z);   // RET 0x14
//
// EAX AT THE RET: 0x8000 after the child loop (the last flag word & 0x8000); 0 when the child pointer is null; when node[1] == 0: node[1] (= 0) in AX with the
// upper half left by the item loop (0 when no item, or the upper half of the callback's EAX when the last item was reported: the callback is called through a
// naked preload thunk that enters it with the original's EAX = the item's word +0x0E (first loop) / the record pointer or the previous callback's EAX (the
// fully-inside loop), callee-EAX rule).
// Plain C++ (loops as loops); the callback is a `call [query+4]` with ECX / EDX inputs (pop count unknown: no stack argument is pushed, assumed 0).
// pad 0x005C867C(4 bytes, executed: `lea esp,[esp]`) and 0x005C87AF(1 byte, executed: `nop`) are not reproduced.
// Verified in the function lab (tests/lab/FUN_005c85c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// The callback: ECX = item dword, EDX = query, EAX preloaded with the original's EAX at the call; no stack argument. Returns the callback's full EAX.
__declspec(naked) uint32_t __fastcall FUN_005c85c0_Cb(uint32_t /*ecx_in*/, void* /*edx_in*/, uint32_t /*eaxIn*/, void* /*fn*/) {
    __asm {
        mov  eax, dword ptr [esp + 4]
        call dword ptr [esp + 8]
        ret  8
    }
}
}

uint32_t __fastcall FUN_005c85c0(void* self, void* /*edx*/, void* query, int32_t depth, int32_t x, int32_t y, int32_t z) {
    uint8_t* const node = static_cast<uint8_t*>(self);
    uint8_t* const q = static_cast<uint8_t*>(query);
    const int32_t d1 = depth + 1;
    const int32_t size = 0x10000 >> (d1 & 31);
    uint32_t eaxv = (h2::rd<uint16_t>(node, 0) >> 3) & 0xFFFu;
    if (eaxv != 0) {
        uint8_t* it = static_cast<uint8_t*>(h2::rdp(q, 0x10)) + (uint32_t)h2::rd<uint16_t>(node, 4) * 16u;
        for (uint32_t n = eaxv; n != 0; --n, it += 16) {
            eaxv = h2::rd<uint16_t>(it, 0x0A);
            if (h2::rd<int32_t>(q, 0x14) >= (int32_t)eaxv) continue;
            if (h2::rd<int32_t>(q, 0x20) <= (int32_t)h2::rd<uint16_t>(it, 0x04)) continue;      // (ECX in the original)
            eaxv = h2::rd<uint16_t>(it, 0x0C);
            if (h2::rd<int32_t>(q, 0x18) >= (int32_t)eaxv) continue;
            if (h2::rd<int32_t>(q, 0x24) <= (int32_t)h2::rd<uint16_t>(it, 0x06)) continue;
            eaxv = h2::rd<uint16_t>(it, 0x0E);
            if (h2::rd<int32_t>(q, 0x1C) >= (int32_t)eaxv) continue;
            if (h2::rd<int32_t>(q, 0x28) <= (int32_t)h2::rd<uint16_t>(it, 0x08)) continue;
            eaxv = FUN_005c85c0_Cb(h2::rd<uint32_t>(it, 0), q, eaxv, h2::rdp(q, 4));
        }
    }
    const uint16_t first = h2::rd<uint16_t>(node, 2);
    eaxv = (eaxv & 0xFFFF0000u) | first;
    if (first == 0) return eaxv;
    uint8_t* p = static_cast<uint8_t*>(h2::rdp(q, 0x0C)) + (uint32_t)first * 6u;
    if (p == nullptr) return 0;
    const int32_t half = size >> 1;
    uint16_t w;
    do {
        w = h2::rd<uint16_t>(p, 0);
        const int32_t cx = (int32_t)((uint32_t)x + (uint32_t)((w & 1) ? half : -half));
        const int32_t cy = (int32_t)((uint32_t)y + (uint32_t)((w & 2) ? half : -half));
        const int32_t cz = (int32_t)((uint32_t)z + (uint32_t)((w & 4) ? half : -half));
        const int32_t xHi = (int32_t)((uint32_t)size + (uint32_t)cx), xLo = (int32_t)((uint32_t)cx - (uint32_t)size);
        const int32_t yHi = (int32_t)((uint32_t)size + (uint32_t)cy), yLo = (int32_t)((uint32_t)cy - (uint32_t)size);
        const int32_t zHi = (int32_t)((uint32_t)size + (uint32_t)cz), zLo = (int32_t)((uint32_t)cz - (uint32_t)size);
        const int32_t minX = h2::rd<int32_t>(q, 0x14);
        if (minX < xHi && h2::rd<int32_t>(q, 0x20) >= xLo && h2::rd<int32_t>(q, 0x18) < yHi && h2::rd<int32_t>(q, 0x24) >= yLo &&
            h2::rd<int32_t>(q, 0x1C) < zHi) {
            const int32_t maxZ = h2::rd<int32_t>(q, 0x28);
            if (maxZ >= zLo) {
                if (minX > xLo || h2::rd<int32_t>(q, 0x20) < xHi || h2::rd<int32_t>(q, 0x18) > yLo || h2::rd<int32_t>(q, 0x24) < yHi ||
                    h2::rd<int32_t>(q, 0x1C) > zLo || maxZ < (int32_t)((uint32_t)cz + (uint32_t)size)) {
                    h2::callThis<uint32_t>(0x005C85C0, p, q, d1, cx, cy, cz);
                } else {
                    const uint32_t cnt = ((uint32_t)w >> 3) & 0xFFFu;
                    if (cnt != 0) {
                        uint8_t* it = static_cast<uint8_t*>(h2::rdp(q, 0x10)) + (uint32_t)h2::rd<uint16_t>(p, 4) * 16u;
                        uint32_t e2 = (uint32_t)(uintptr_t)p;          // EAX at the first call: the record pointer, then each callback's EAX
                        for (uint32_t n = cnt; n != 0; --n, it += 16)
                            e2 = FUN_005c85c0_Cb(h2::rd<uint32_t>(it, 0), q, e2, h2::rdp(q, 4));
                    }
                    const uint16_t c2 = h2::rd<uint16_t>(p, 2);
                    if (c2 != 0) {
                        uint8_t* e = static_cast<uint8_t*>(h2::rdp(q, 0x0C)) + (uint32_t)c2 * 6u;
                        if (e != nullptr) {
                            uint16_t w2;
                            do {
                                h2::callThis<uint32_t>(0x005C8810, e, q);
                                w2 = h2::rd<uint16_t>(e, 0);
                                e += 6;
                            } while ((w2 & 0x8000) == 0);
                        }
                    }
                }
            }
        }
        w = h2::rd<uint16_t>(p, 0);
        p += 6;
    } while ((w & 0x8000) == 0);
    return 0x8000u;
}

} // namespace h2::impl
