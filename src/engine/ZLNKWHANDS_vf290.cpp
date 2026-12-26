// ZLNKWHANDS::vf290 -- 0x00484300 -- forward six arguments to vf289 of this with a leading 0.
//
//   uint32_t __thiscall ZLNKWHANDS_vf290(ZLNKWHANDS* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);   // RET 0x18; RETURNS vf289's EAX
//
// return this.vf289(0, a1, a2, a3, a4, a5, a6);
// (The original copies a3..a6 into a 16-byte block at the bottom of its frame so they sit directly below a1, a2 and the 0 as the callee's last four arguments.)
//
// EAX AT THE RET (it was `void` until 2026-10-11; HOOKED in the played set): the CALL is the last instruction that matters (POP ESI / RET 0x18 do not touch EAX), so EAX is
// whatever vf289 leaves. vf289 (0x00484340) does not always write EAX: its first action is `mov al,[this+0x40D]; test al,al; jne exit`, and on that early exit EAX =
// (EAX AT ITS ENTRY & 0xFFFFFF00) | that flag byte. The EAX at its entry is, in the original, the VTABLE POINTER (`MOV EAX,[ECX]` at the top of vf290, kept for
// `CALL [EAX+0x484]`). A C++ call cannot choose EAX, so the call goes through a small naked thunk (CallVf289) that loads ECX and EAX = [ECX] and pushes (0, a1..a6)
// exactly like the original.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf290.cpp), full EAX compared; the vf289 mock is a naked EAX pass-through that sometimes writes only AL.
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
// ecx = self ; push a6..a1, 0 ; mov eax,[ecx] ; call [eax+0x484]   (vtable slot 289; the callee pops its 7 stack arguments; this thunk pops its own 7 dwords)
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf290_CallVf289(void* self, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    __asm {
        mov  ecx, [esp + 4]
        push dword ptr [esp + 28]                           // a6   (each push moves ESP by 4, so the next lower argument sits at the same displacement)
        push dword ptr [esp + 28]                           // a5
        push dword ptr [esp + 28]                           // a4
        push dword ptr [esp + 28]                           // a3
        push dword ptr [esp + 28]                           // a2
        push dword ptr [esp + 28]                           // a1
        push 0
        mov  eax, [ecx]
        call dword ptr [eax + 0x484]
        ret  28
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf290(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    return ZLNKWHANDS_vf290_CallVf289(self, a1, a2, a3, a4, a5, a6);
}

} // namespace h2::impl
