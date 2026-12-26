// ZLNKWHANDS::vf293 -- 0x004845E0 -- vf291(0, 0, 0, 0, -1), then flag byte this->0x40D = 1.
//
//   uint32_t __thiscall ZLNKWHANDS_vf293(ZLNKWHANDS* this);                                           // RET; RETURNS vf291's EAX (callers read it)
//
// uint32_t r = this.vf291(0, 0, 0, 0, 0xFFFFFFFF);  this->0x40D = 1;  return r;
// (The original builds the five arguments with SUB ESP,0x10 + stores + one PUSH; the callee pops all 20 bytes.)
//
// EAX AT THE RET (it was `void` until 2026-10-11): after the CALL only POPs and `mov byte [esi+0x40D],1` follow, none writes EAX, so EAX is whatever vf291 leaves.
// vf291 (0x00481BA0) does not always write EAX: its first action is `mov al,[this+0x40D]; test al,al; jne exit`, and on that early exit EAX =
// (EAX AT ITS ENTRY & 0xFFFFFF00) | that flag byte. The EAX at its entry is, in the original, 0 (`XOR EAX,EAX` that fills the first argument slot; nothing writes EAX
// again before the call). A C++ call cannot choose EAX, so the call goes through a small naked thunk (CallVf291) that loads ECX = this, EAX = 0 and pushes the five
// arguments. (ZHITMAN2's override of slot 291 is a different function; whatever it does with EAX happens inside the call.)
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf293.cpp), full EAX compared; the vf291 mock is a naked EAX pass-through that sometimes writes only AL.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// ecx = self ; push -1,0,0,0,0 ; xor eax,eax ; call [vtable + 0x48C]   (vtable slot 291; the callee pops its 5 stack arguments)
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf293_CallVf291(void* self) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [ecx]
        push -1
        push 0
        push 0
        push 0
        push 0
        xor  eax, eax
        call dword ptr [edx + 0x48C]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf293(void* self, void* /*edx*/) {
    const uint32_t r = ZLNKWHANDS_vf293_CallVf291(self);
    wr<uint8_t>(self, 0x40D, 1);
    return r;                                                               // the byte store does not touch EAX
}

} // namespace h2::impl
