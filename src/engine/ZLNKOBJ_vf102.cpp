// ZLNKOBJ::vf102 -- 0x0047C560 -- run vf181(1) and vf194, then copy four dwords of state to the +0x71.. block and clear two of the originals.
//
//   uint32_t __thiscall ZLNKOBJ_vf102(ZLNKOBJ* this);                                                 // RET; EAX = 0 (full register)
//
// this.vf181(1);  this.vf194();
// this->0x71 = this->0x5C;  this->0x75 = this->0x60;  this->0x79 = this->0x64;  this->0x7D = this->0x68;  this->0x64 = 0;  this->0x68 = 0;
// (all fields are unaligned; the source dwords are read after both calls). return 0.
// EAX AT THE RET: the last EAX write of the original is `XOR EAX,EAX` (it doubles as the zero stored into 0x64 / 0x68) and nothing touches EAX afterwards, so the whole of
// EAX is 0 (it was declared void until 2026-10-11). The results of vf181 / vf194 are overwritten and do not reach EAX.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf102.cpp, full EAX compared). Hooked in the played set.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf102(void* self, void* /*edx*/) {
    h2::vcall<void>(self, 181, 1u);
    h2::vcall<void>(self, 194);
    const uint32_t a = rd<uint32_t>(self, 0x5C);
    const uint32_t b = rd<uint32_t>(self, 0x60);
    const uint32_t c = rd<uint32_t>(self, 0x64);
    const uint32_t d = rd<uint32_t>(self, 0x68);
    wr<uint32_t>(self, 0x71, a);
    wr<uint32_t>(self, 0x75, b);
    wr<uint32_t>(self, 0x79, c);
    wr<uint32_t>(self, 0x7D, d);
    wr<uint32_t>(self, 0x64, 0);
    wr<uint32_t>(self, 0x68, 0);
    return 0u;
}

} // namespace h2::impl
