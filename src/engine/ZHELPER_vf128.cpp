// ZHELPER::vf128 -- 0x00441C40 -- when bit 3 of the byte at this+0x18 is set: vf30(a1, a2), take over a vector, tell the object at this->0x8.
//
//   uint32_t __thiscall ZHELPER_vf128(ZHELPER* this, uint32_t a1, uint32_t a2, const void* src, uint32_t);    // RET 0x10 (the fourth argument is not read); RETURNS EAX (callers use it)
//
// if (!(this->0x18 & 8)) return;                                  // EAX: the original never writes it on this path -> returns the CALLER's EAX (entryEax)
// this.vf30(a1, a2);  this->0x28 = src[0];  this->0x2C = src[1];  this->0x30 = src[2];                       // read / write interleaved, like the original
// 0x00404C80(this->0x8)  [original code: a plain RET (C3)];       // EAX: the call leaves EAX alone, so the result is the last EAX load, `mov eax,[eax+8]` = src[2]
// EAX AUDIT: flag bit clear -> entryEax; flag bit set -> src[2] (the dword read before it is stored to this+0x30, also when src overlaps the destination).
// Verified in the function lab (tests/lab/ZHELPER_vf128.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHELPER_vf128(void* self, uint32_t entryEax, uint32_t a1, uint32_t a2, const void* src, uint32_t /*a4*/) {
    if ((rd<uint8_t>(self, 0x18) & 8u) == 0) return entryEax;
    h2::vcall<void>(self, 30, a1, a2);
    wr<uint32_t>(self, 0x28, rd<uint32_t>(src, 0x0));
    wr<uint32_t>(self, 0x2C, rd<uint32_t>(src, 0x4));
    const uint32_t v2 = rd<uint32_t>(src, 0x8);
    wr<uint32_t>(self, 0x30, v2);
    h2::callThis<void>(0x00404C80u, rdp(self, 0x8));
    return v2;
}

} // namespace h2::impl
