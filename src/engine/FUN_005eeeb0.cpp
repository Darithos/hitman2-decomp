// FUN_005eeeb0 -- 0x005EEEB0 -- vtable method (slot 108 of the class with vtable 0x00661810; data refs 0x006615D0, 0x006619C0): look something up through slot 109 and, when it found
// something, pass the result to slot 21.
//
//   uint32_t __thiscall FUN_005eeeb0(void* this, uint32_t a, uint32_t b);   // RET 8; EAX = 0 (`xor eax,eax`) or the result of the second virtual call
//
//   r1 = this.vf109(a, b);                              // call [vt+0x1B4], ECX = this, TWO stack arguments (pushed b, a; slot target 0x005EEEE0: RET 8); EAX = the vtable pointer at the call
//   if (r1 == 0) return 0;
//   return this.vf21(r1);                               // vtable re-read; call [vt+0x54], ECX = this, one stack argument (slot target 0x005EF0E0: RET 4); EAX = r1 at the call
//
// Callee-EAX (R1): both calls' results reach EAX (r1 is tested as a whole dword and re-enters the second call as its EAX; the second result is ours), and a virtual callee may
// return without writing EAX: both calls go through naked preload thunks that enter the slot with the original's EAX (the vtable pointer for the first, r1 for the second).
// Verified in the function lab (tests/lab/FUN_005eeeb0.cpp: naked EAX pass-through mocks that log their entry EAX). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,eaxIn ; mov edx,[ecx] ; push b ; push a ; call [edx+0x1B4]
__declspec(naked) uint32_t __stdcall FUN_005eeeb0_Call1B4(void* /*obj*/, uint32_t /*eaxIn*/, uint32_t /*a*/, uint32_t /*b*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push dword ptr [esp + 16]
        push dword ptr [esp + 16]
        call dword ptr [edx + 1B4h]
        ret  16
    }
}
// mov ecx,obj ; mov eax,arg ; mov edx,[ecx] ; push eax ; call [edx+0x54]
__declspec(naked) uint32_t __stdcall FUN_005eeeb0_Call54(void* /*obj*/, uint32_t /*arg = eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 54h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005eeeb0(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    const uint32_t r1 = FUN_005eeeb0_Call1B4(self, vt, a, b);
    if (r1 == 0u) return 0u;
    return FUN_005eeeb0_Call54(self, r1);
}

} // namespace h2::impl
