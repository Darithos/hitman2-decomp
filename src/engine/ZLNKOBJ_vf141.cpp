// ZLNKOBJ vtable slot 141 -- 0x0047E0F0 -- queue two requests with the helper at this+0x6C, each scaled by the object's int range (+0x64 minus +0x60).
//
//   uint32_t __thiscall ZLNKOBJ_vf141(ZLNKOBJ* this, ZLNKOBJ* a, float x, ZLNKOBJ* b, float y, uint32_t p5, uint32_t p6);   // RET 0x18; RETURNS the second 0x006133E0 result
//
// resA = (float)( (int)(a->+0x64 - a->+0x60) * x );   resB = (float)( (int)(b->+0x64 - b->+0x60) * y );          // x87 FILD / FMUL m32 / FSTP m32 (the exact instructions are
//         executed in __asm, so the result is the same at any FPU precision control and for any NaN payload); both are computed before the first call
// r1 = this.vf155(a);                                    // slot 155 (0x26C), RET 4, result in EAX
// callThis(0x006133E0, this->+0x6C, r1, a, resA, p6, 4);       // 0x006133E0: __thiscall RET 0x14 (5 stack args; MSVC pushed the vf155 argument and the other four so that the callee
//                                                              // sees the vf155 result first)
// r2 = this.vf155(b);
// return callThis(0x006133E0, this->+0x6C, r2, b, resB, p5, 0);          // this->+0x6C is re-read after every vf155 call
// EAX AT THE RET: the result of the second 0x006133E0 call, in full (the original does nothing after it). The int differences are 32-bit wrapping subtractions read in the
// order a+0x60, a+0x64, b+0x60, b+0x64. The original reuses its own argument slots as scratch for the int differences and the float results; not observable, not reproduced.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf141.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {

// 0x0047E103 / 0x0047E10F / 0x0047E120 : FILD dword [diff]; FMUL float [scaleBits]; FSTP float [result]
uint32_t __cdecl ZLNKOBJ_vf141_scaled(uint32_t diff, uint32_t scaleBits) {
    uint32_t result;
    __asm {
        fild  dword ptr [diff]
        fmul  dword ptr [scaleBits]
        fstp  dword ptr [result]
    }
    return result;
}

} // namespace

uint32_t __fastcall ZLNKOBJ_vf141(void* self, void* /*edx*/, void* a, uint32_t xBits, void* b, uint32_t yBits, uint32_t p5, uint32_t p6) {
    const uint32_t a60 = rd<uint32_t>(a, 0x60);
    const uint32_t a64 = rd<uint32_t>(a, 0x64);
    const uint32_t resA = ZLNKOBJ_vf141_scaled(a64 - a60, xBits);
    const uint32_t b60 = rd<uint32_t>(b, 0x60);
    const uint32_t b64 = rd<uint32_t>(b, 0x64);
    const uint32_t resB = ZLNKOBJ_vf141_scaled(b64 - b60, yBits);
    const uint32_t r1 = h2::vcall<uint32_t>(self, 155, a);
    h2::callThis<uint32_t>(0x006133E0, rdp(self, 0x6C), r1, a, resA, p6, 4u);
    const uint32_t r2 = h2::vcall<uint32_t>(self, 155, b);
    return h2::callThis<uint32_t>(0x006133E0, rdp(self, 0x6C), r2, b, resB, p5, 0u);
}

} // namespace h2::impl
