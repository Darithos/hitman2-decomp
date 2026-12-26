// ZMoveOnSpline::vf178 -- 0x00592B30 -- two one-shot triggers: when vf6 of the object at this->0x5C falls to / below a threshold, set a flag and notify via vf72.
//
//   uint32_t __thiscall ZMoveOnSpline_vf178(ZMoveOnSpline* this);                                     // RET; callers read EAX (see below)
//
// if (!this->0xD1) { r = this->0x5C.vf6();  if (r <= this->0xCC) { this->0xD1 = 1;  this.vf72(this, (uint16_t)this->0x199, 0); } }
// if (!this->0xD0) { r = this->0x5C.vf6();  if (r <= (float)0x0063B628) { this->0xD0 = 1;  this.vf72(this, (uint16_t)this->0x197, 0); } }
// (vf6 returns a float in ST0; NaN never triggers; the 16-bit fields are unaligned and zero-extended; 0x0063B628 is a float constant in the exe.)
//
// EAX at return (eax_task.md audit): EAX is threaded through the whole function exactly like the original does (eax):
//   start                       : the CALLER's EAX on entry -> `entryEax` (the hook stub copies the caller's EAX into EDX for the functions whose second parameter
//                                 is named `entryEax`);
//   `MOV AL,[this+0xD1]`        : eax = (eax & 0xFFFFFF00) | this->0xD1;
//   first check, vf6 called     : `FCOMP ; FNSTSW AX` -> eax = (EAX the vf6 callee left & 0xFFFF0000) | x87 status word. The callee's EAX and the live FPU status word
//                                 (C0/C2/C3 of the compare, TOP, sticky exception bits) are only observable from assembly, so the vf6 call + compare + FNSTSW AX are
//                                 done by vf178_check() with the SAME instructions as the original (`__asm`);
//   first check fired           : eax = the result of the vf72 call (full dword);
//   `MOV AL,[this+0xD0]`        : eax = (eax & 0xFFFFFF00) | this->0xD0;   when non-zero this is the return value;
//   second check, vf6 called    : eax = vf178_check() as above;  fired: eax = the result of the second vf72 call.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf178.cpp): both lambdas start with FNCLEX (sticky x87 bits of earlier code would differ), the vf6 mock
// leaves a scripted EAX, and all 32 bits of EAX are compared on every path. Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

// One check of the original, instruction for instruction:   mov ecx,obj ; mov eax,[ecx] ; call [eax+0x18] (vf6, float in ST0) ; fcomp [thr] ; fnstsw ax ;
// test ah,0x41 ; jp not_fired.   Returns EAX right after the FNSTSW AX and sets *fire to 1 when the JP was not taken (ST0 <= *thr, NaN never).
static __declspec(noinline) uint32_t ZMoveOnSpline_vf178_check(void* obj, const void* thr, uint32_t* fire) {
    uint32_t axOut = 0;
    uint32_t fired = 0;
    __asm {
        mov ecx, obj
        mov eax, dword ptr [ecx]
        call dword ptr [eax + 0x18]
        mov edx, thr
        fcomp dword ptr [edx]
        fnstsw ax
        mov axOut, eax
        test ah, 0x41
        jp not_fired
        mov fired, 1
    not_fired:
    }
    *fire = fired;
    return axOut;
}

uint32_t __fastcall ZMoveOnSpline_vf178(void* self, uint32_t entryEax) {
    const uint8_t d1 = rd<uint8_t>(self, 0xD1);
    uint32_t eax = (entryEax & 0xFFFFFF00u) | d1;
    if (d1 == 0) {
        uint32_t fire = 0;
        eax = ZMoveOnSpline_vf178_check(rdp(self, 0x5C), static_cast<const uint8_t*>(self) + 0xCC, &fire);
        if (fire) {
            wr<uint8_t>(self, 0xD1, 1);
            eax = h2::vcall<uint32_t>(self, 72, static_cast<const void*>(self), static_cast<uint32_t>(rd<uint16_t>(self, 0x199)), 0u);
        }
    }
    const uint8_t d0 = rd<uint8_t>(self, 0xD0);
    eax = (eax & 0xFFFFFF00u) | d0;
    if (d0 == 0) {
        uint32_t fire = 0;
        eax = ZMoveOnSpline_vf178_check(rdp(self, 0x5C), reinterpret_cast<const void*>(static_cast<uintptr_t>(0x0063B628u)), &fire);
        if (fire) {
            wr<uint8_t>(self, 0xD0, 1);
            eax = h2::vcall<uint32_t>(self, 72, static_cast<const void*>(self), static_cast<uint32_t>(rd<uint16_t>(self, 0x197)), 0u);
        }
    }
    return eax;
}

} // namespace h2::impl
