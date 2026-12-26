// ZSlider vtable slot 208 -- 0x004C3550 -- return __ftol( (double)(int)(this[0xA8] - this[0xA4]) * (float)this[0xB4] + (int)this[0xA4] + (float)[0x0063B628] ).
//
//   uint32_t __thiscall ZSlider_vf208(ZSlider* this);                              // RET 0 (__ftol's `ret`); EAX = the truncated integer (low dword); EDX would hold the high dword (not returned here)
//
//   diff = this[0xA8] - this[0xA4];                       // 32-bit wrap-around subtraction, signed
//   ST0  = FILD diff ; FMUL float [this+0xB4] ; FIADD [this+0xA4] (the original re-reads the value it parked in the stack slot below ESP) ; FADD float [0x0063B628]   (.rdata constant)
//   return __ftol();                                      // `jmp 0x005A145C`: value in ST0 (no store in between: live x87 precision), EAX = low dword of the truncated integer
//
// The whole FPU sequence and the call to __ftol run in one __asm block (precision control / NaN payloads / the unrounded intermediate matter). EAX AT THE RET: __ftol writes all of EAX.
// Verified in the function lab (tests/lab/ZSlider_vf208.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSlider_vf208(void* self, void* /*edx*/) {
    const int32_t a4 = rd<int32_t>(self, 0xA4);
    const int32_t diff = static_cast<int32_t>(rd<uint32_t>(self, 0xA8) - static_cast<uint32_t>(a4));
    const uint8_t* const base = static_cast<const uint8_t*>(self);
    const uintptr_t ftol = h2::resolveCall(0x005A145C);
    uint32_t r;
    __asm {
        mov  ecx, base
        mov  edx, ftol
        fild diff
        fmul dword ptr [ecx + 0xB4]
        fiadd a4
        mov  eax, 0x0063B628
        fadd dword ptr [eax]
        call edx
        mov  r, eax
    }
    return r;
}

} // namespace h2::impl
