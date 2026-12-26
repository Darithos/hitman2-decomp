// FUN_00528a00 -- 0x00528A00 -- zhitman2controls.cpp: turns the control-request bits of this+8 into action bits of the owner object (this+4): bit 0 / bit 1 / bit 2 / bit 3 of the request word each
// set bits in owner+0x440 (and, for bits 2 / 3 without bits 0 / 1, in the unaligned dword owner+0xB61), depending on a "ready" test built from request bits 4 / 5 / 6, owner+0xD90, owner+0x1161
// and the byte [owner+0x1256]+0x478; finally owner+0x11D3 = (this+8 != 0).
//
//   uint32_t __thiscall FUN_00528a00(void* this);   // plain RET, no stack arguments; ECX = this (read before written)
//   EAX = this+8 (re-read at the end) with AL replaced by (this+8 != 0): `mov eax,[edi+8] ; test eax,eax ; setnz al` -- bits 8..31 are the request word's, returned in full.
//
// Plain C++ (no calls, no x87). Verified in the function lab (tests/lab/FUN_00528a00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00528a00(void* self, void* /*edx*/) {
    const uint32_t req = h2::rd<uint32_t>(self, 0x8);
    const uint8_t b0 = (uint8_t)(req & 1u);
    const uint8_t b1 = (uint8_t)((req >> 1) & 1u);
    const uint8_t b3 = (uint8_t)((req >> 3) & 1u);
    void* o = h2::rdp(self, 0x4);
    const uint32_t d90 = h2::rd<uint32_t>(o, 0xD90);
    const uint8_t b2 = (uint8_t)((req >> 2) & 1u);
    uint8_t b4 = (uint8_t)((req >> 4) & 1u);
    if (d90 == 0) b4 |= h2::rd<uint8_t>(o, 0x1161);
    const uint8_t b6 = (uint8_t)((req >> 6) & 1u);
    const uint8_t b5 = (uint8_t)((req >> 5) & 1u);
    const bool ready = b4 != 0 && b5 == 0 && b6 == 0;

    if (b0) {
        uint32_t v;
        if (ready && h2::rd<uint8_t>(h2::rdp(o, 0x1256), 0x478) == b5) v = h2::rd<uint32_t>(o, 0x440) | 2u;
        else v = h2::rd<uint32_t>(o, 0x440) | 1u;
        h2::wr<uint32_t>(o, 0x440, v);
    }
    if (b1) {
        uint32_t v = h2::rd<uint32_t>(o, 0x440) | 4u;
        h2::wr<uint32_t>(o, 0x440, v);
        if (ready && h2::rd<uint8_t>(h2::rdp(h2::rdp(self, 0x4), 0x1256), 0x478) == b5) v |= 2u;   // re-reads this+4
        else v |= 1u;
        h2::wr<uint32_t>(o, 0x440, v);
    }
    do {
        if (!b2) break;
        uint32_t v;
        if (ready) {
            v = h2::rd<uint32_t>(o, 0x440) | 2u;
            h2::wr<uint32_t>(o, 0x440, v);
            if (!b0 && !b1) { h2::wr<uint32_t>(o, 0xB61, h2::rd<uint32_t>(o, 0xB61) | 4u); break; }
        } else {
            v = h2::rd<uint32_t>(o, 0x440);
        }
        h2::wr<uint32_t>(o, 0x440, v | 8u);
    } while (false);
    do {
        if (!b3) break;
        uint32_t v;
        if (ready) {
            v = h2::rd<uint32_t>(o, 0x440) | 2u;
            h2::wr<uint32_t>(o, 0x440, v);
            if (!b0 && !b1) { h2::wr<uint32_t>(o, 0xB61, h2::rd<uint32_t>(o, 0xB61) | 8u); break; }
        } else {
            v = h2::rd<uint32_t>(o, 0x440);
        }
        h2::wr<uint32_t>(o, 0x440, v | 0x10u);
    } while (false);

    const uint32_t fin = h2::rd<uint32_t>(self, 0x8);
    const uint8_t nz = fin != 0 ? 1 : 0;
    h2::wr<uint8_t>(h2::rdp(self, 0x4), 0x11D3, nz);
    return (fin & 0xFFFFFF00u) | nz;
}

} // namespace h2::impl
