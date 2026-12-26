// ZLNKOBJ vtable slot 197 -- 0x0047F5E0 -- notify 0x00613880 with `this`, then return a product of three floats of the 0x30-byte record number `index`.
//
//   float __thiscall ZLNKOBJ_vf197(ZLNKOBJ* this, int32_t index);     // RET 4, result in ST0
//
// callThis(0x00613880, this->[+0x6C], this)                    ; __thiscall, RET 4 (ECX = the dword at this+0x6C, one stack dword = this); its result is not used
// base = this.vf170();                                         ; vtable slot 170 (0x2A8), no arguments; a table of 0x30-byte records
// e = base + (uint32_t)index * 0x30                            ; 32-bit arithmetic (lea ecx,[ecx+ecx*2]; shl ecx,4)
// result = (e.float[+0x18] * e.float[+0x14]) * e.float[+0x10]  ; x87: FLD [e+0x18]; FMUL [e+0x14]; FMUL [e+0x10]; left in ST0 (extended precision, not stored)
// The float operands are loaded in that order after the virtual call returned. Computed in double like the original's x87 chain; the float return rounds ST0 to float.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf197.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

float __fastcall ZLNKOBJ_vf197(void* self, void* /*edx*/, int32_t index) {
    h2::callThis<uint32_t>(0x00613880, rdp(self, 0x6C), self);
    const uint8_t* const base = static_cast<const uint8_t*>(h2::vcall<const void*>(self, 170));
    const uint8_t* const e = base + static_cast<uint32_t>(index) * 0x30u;          // 32-bit address arithmetic: wraps like the original's lea / shl
    const double a = rd<float>(e, 0x18);
    const double b = rd<float>(e, 0x14);
    const double d = rd<float>(e, 0x10);
    return static_cast<float>((a * b) * d);
}

} // namespace h2::impl
