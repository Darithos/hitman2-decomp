// ZCameraOverlay::vf111 -- 0x00448020 -- when `src` answers vf115(0x2000FA), copy twelve fields from it.
//
//   uint32_t __thiscall ZCameraOverlay_vf111(ZCameraOverlay* this, const void* src);                    // RET 4; EAX: see below (callers use it)
//
// r = src.vf115(0x2000FA);  if (!(r & 0xFF)) return r;                                                  // TEST AL,AL / JZ: EAX stays the FULL vf115 result (upper 24 bits too)
// this->0xBC = src->0xBC (byte);  then dwords, in this order:  0xA0, 0xA4, 0xA8, 0xB8, 0xBD (unaligned), 0x88, 0x8C, 0x90, 0x94, 0x98, 0x9C, 0x80    // interleaved read / write
// return the dword read from src->0x9C;                                                                 // the last write to EAX is MOV EAX,[ESI+0x9C] (the 0x80 copy goes through ECX)
// (It was `void` until 2026-10-11: the original leaves the vf115 result on the early exit and src->0x9C on the copy path.)
// vf115 is ZGEOM_vf115 (0x0043E880) in the game: it ends in XOR AL,AL / MOV AL,1 with EAX = 0 / a node pointer before, so on the early exit EAX = 0 there; the code
// does not depend on that (it returns whatever EAX the callee left).
// Verified in the function lab (tests/lab/ZCameraOverlay_vf111.cpp), full EAX compared. Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCameraOverlay_vf111(void* self, void* /*edx*/, const void* src) {
    static const unsigned kOffsets[10] = {0xA0, 0xA4, 0xA8, 0xB8, 0xBD, 0x88, 0x8C, 0x90, 0x94, 0x98};
    const uint32_t r = h2::vcall<uint32_t>(src, 115, 0x2000FAu);
    if ((r & 0xFFu) == 0) return r;
    wr<uint8_t>(self, 0xBC, rd<uint8_t>(src, 0xBC));
    for (int i = 0; i < 10; ++i) wr<uint32_t>(self, kOffsets[i], rd<uint32_t>(src, kOffsets[i]));
    const uint32_t e = rd<uint32_t>(src, 0x9C);                                // stays in EAX
    wr<uint32_t>(self, 0x9C, e);
    wr<uint32_t>(self, 0x80, rd<uint32_t>(src, 0x80));
    return e;
}

} // namespace h2::impl
