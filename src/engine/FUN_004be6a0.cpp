// FUN_004be6a0 -- 0x004BE6A0 -- message-filter method (winsys.cpp; a vtable entry of CMouseGroup at 0x0064FF74 and of 28 more vtables): when the low word of the first argument is 0x8000 ask
// the object (virtual slot 34) about the second argument and, if the answer's low byte is non-zero, set the byte [a2+0x10] to 1. Always returns 0.
//
//   uint32_t __thiscall FUN_004be6a0(void* this, uint32_t a1, void* a2);   // RET 8; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   if ((uint16_t)a1 == 0x8000) {                  // `cmp word ptr [esp+4],0x8000`
//       r = this.vf34(a2);                         // call [vt+0x88], one stack argument (the targets seen, e.g. 0x004BE6D0 WndMessage, end in RET 4), ECX = this
//       if ((uint8_t)r != 0) *(uint8_t*)(a2 + 0x10) = 1;    // `test al,al ; jz`: only AL is tested
//   }
//   return 0;
//
// Slot: 0x88 / 4 = 34, counted from the vtable 0x0064FF40 that CMouseGroup's constructor 0x004BE66F stores into [this]; the entry sits in 29 vtables (the receiver can be any of them).
// Callee-EAX: the result is only tested through AL, but a virtual callee may return without writing EAX (AL = the vtable pointer's low byte); the call goes through a naked preload thunk with
// EAX = the vtable pointer (`mov eax,[ecx]`) and the lab mock is a naked pass-through, so the branch is driven by the true AL.
// Verified in the function lab (tests/lab/FUN_004be6a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push a2 ; call [eax+0x88]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall FUN_004be6a0_Call34(void* /*obj*/, void* /*a2*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x88]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004be6a0(void* self, void* /*edx*/, uint32_t a1, void* a2) {
    if (static_cast<uint16_t>(a1) == 0x8000u) {
        const uint32_t r = FUN_004be6a0_Call34(self, a2);
        if (static_cast<uint8_t>(r) != 0u) wr<uint8_t>(a2, 0x10, 1);
    }
    return 0u;
}

} // namespace h2::impl
