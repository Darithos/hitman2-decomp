// ZHELPER::vf130 -- 0x00441BF0 -- when bit 1 of the byte at this+0x18 is set: vf30(a1, a2), take over a vector and a value, tell the object at this->0x8.
//
//   uint32_t __thiscall ZHELPER_vf130(ZHELPER* this, uint32_t a1, uint32_t a2, const void* src, uint32_t a4);    // RET 0x10; RETURNS EAX (callers use it)
//
// if (!(this->0x18 & 2)) return;                                  // EAX: the original never writes it on this path -> returns the CALLER's EAX (entryEax)
// this.vf30(a1, a2);  this->0x1C = src[0];  this->0x20 = src[1];  this->0x24 = src[2];  this->0x3C = a4;           // read / write interleaved, like the original
// 0x00404C80(this->0x8)  [original code: a plain RET (C3)];       // EAX: the call leaves EAX alone, so the result is the last EAX load, `mov eax,[eax+8]` = src[2]
// EAX AUDIT: flag bit clear -> entryEax; flag bit set -> src[2] (the dword read before it is stored to this+0x24, also when src overlaps the destination).
// Verified in the function lab (tests/lab/ZHELPER_vf130.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHELPER_vf130(void* self, uint32_t entryEax, uint32_t a1, uint32_t a2, const void* src, uint32_t a4) {
    if ((rd<uint8_t>(self, 0x18) & 2u) == 0) return entryEax;
    h2::vcall<void>(self, 30, a1, a2);
    wr<uint32_t>(self, 0x1C, rd<uint32_t>(src, 0x0));
    wr<uint32_t>(self, 0x20, rd<uint32_t>(src, 0x4));
    const uint32_t v2 = rd<uint32_t>(src, 0x8);
    wr<uint32_t>(self, 0x24, v2);
    wr<uint32_t>(self, 0x3C, a4);
    h2::callThis<void>(0x00404C80u, rdp(self, 0x8));
    return v2;
}

} // namespace h2::impl
