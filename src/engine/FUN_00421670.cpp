// FUN_00421670 -- 0x00421670 -- vtable method (slot 4 of the class with vtable 0x0063F4F0, data ref 0x0063F500): call 0x00421C80 with (0, *(this+4), arg) on the object at this+0x104.
//
//   uint32_t __thiscall FUN_00421670(void* this, uint32_t a1);    // RET 4 (no direct caller); EAX = the result of 0x00421C80 (it writes only AL: `xor al,al`), see below
//
//   p = this.vf1();                          // call [vt+4]: slot 1 is 0x005B34F0 = `lea eax,[ecx+4] ; ret`, NO stack argument: the `push a1` before the call stays on the stack and is the
//                                            //   THIRD argument of the 0x00421C80 call (the pushes since the previous call add up the same for both readings; the callee RET 12 decides)
//   r = 0x005B3060(p)                        // __thiscall, no stack argument: `mov eax,[ecx] ; ret`  (r = *(this+4))
//   return 0x00421C80(this->0x104 /*ECX, re-read*/, 0, r, a1);          // __thiscall, RET 12 = three stack arguments (first = 0, second = r, third = a1), EAX at the call = r
//
// Callee-EAX (R1): 0x00421C80 ends in `xor al,al ; ... ret 0xC` (only AL written), so the original's EAX = (r & 0xFFFFFF00): the call goes through a naked thunk that loads ECX and EAX = r
// like the original (F1670_Call3), and the lab mock is a naked pass-through. Slot 1 and 0x005B3060 are fully written (`lea eax` / `mov eax,[ecx]`).
// Verified in the function lab (tests/lab/FUN_00421670.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,ecxv ; mov eax,eaxIn ; push s2 ; push s1 ; push s0 ; call fn        (fn = the lab-resolvable address of an original __thiscall callee with RET 12)
__declspec(naked) uint32_t __stdcall F1670_Call3(uintptr_t /*fn*/, void* /*ecxv*/, uint32_t /*eaxIn*/, uint32_t /*s0*/, uint32_t /*s1*/, uint32_t /*s2*/) {
    __asm {
        push dword ptr [esp + 18h]
        push dword ptr [esp + 18h]
        push dword ptr [esp + 18h]
        mov  ecx, [esp + 14h]
        mov  eax, [esp + 18h]
        mov  edx, [esp + 10h]
        call edx
        ret  18h
    }
}
} // namespace

uint32_t __fastcall FUN_00421670(void* self, void* /*edx*/, uint32_t a1) {
    void* const p = h2::vcall<void*>(self, 1);
    const uint32_t r = h2::callThis<uint32_t>(0x005B3060, p);
    return F1670_Call3(h2::resolveCall(0x00421C80), h2::rdp(self, 0x104), r, 0u, r, a1);
}

} // namespace h2::impl
