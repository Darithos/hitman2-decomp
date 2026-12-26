// ZScrollArea vtable slot 217 -- 0x004C1920 -- call this.vf173(); return __ftol(0x0040C8E0(2 * (float)(this->0x8)[0x44])).
//
//   uint32_t __thiscall ZScrollArea_vf217(ZScrollArea* this);                      // RET 0 (__ftol's `ret`); EAX = the truncated integer (low dword); EDX would hold the high dword (not returned here)
//
//   this.vf173();                                                                  // slot 0x2B4/4 = 173, no args, result ignored (EAX is overwritten below)
//   float arg = (float)(2.0 * (float)(*(float*)(this->0x8 + 0x44)));               // FLD m32 ; FADD ST0,ST0 ; FSTP m32 into a pushed slot (x87: live precision, signalling NaN quieted by FLD)
//   ST0 = 0x0040C8E0(arg);                                                         // __stdcall (RET 4), float result in ST0: FLD arg ; FSUB [0x0068346C] ; FRNDINT
//   return __ftol();                                                               // `jmp 0x005A145C`: value in ST0 (not stored in between: full x87 width), EAX = low dword of the truncated integer
//
// The FPU part (FLD / FADD / FSTP, the call and the __ftol tail call) runs in one __asm block in the original's order so ST0 never leaves the FPU between 0x0040C8E0 and __ftol.
// EAX AT THE RET: __ftol writes all of EAX (`mov eax,[ebp-0xc]`).
// Verified in the function lab (tests/lab/ZScrollArea_vf217.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollArea_vf217(void* self, void* /*edx*/) {
    h2::vcall<uint32_t>(self, 173);
    const void* const obj = rdp(self, 0x8);
    const uintptr_t f40C8E0 = h2::resolveCall(0x0040C8E0);
    const uintptr_t ftol = h2::resolveCall(0x005A145C);
    uint32_t r;
    __asm {
        mov  ecx, obj
        mov  edx, f40C8E0
        fld  dword ptr [ecx + 0x44]
        fadd st(0), st(0)
        sub  esp, 4
        fstp dword ptr [esp]
        call edx
        mov  eax, ftol
        call eax
        mov  r, eax
    }
    return r;
}

} // namespace h2::impl
