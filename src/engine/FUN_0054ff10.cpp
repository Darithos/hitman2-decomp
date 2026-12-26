// FUN_0054ff10 -- 0x0054FF10 -- renderbase.cpp: for each of 13 set bits of the mask at this+0x9C, fetch the slot object and tell it the value stored in the table at this+0xA0.
//
//   uint32_t __thiscall FUN_0054ff10(void* this);   // plain RET, no stack argument
//
//   for (i = 0; i < 13; ++i)                                     // `inc esi ; cmp esi,0xd ; jc`
//       if ([this+0x9C] & (1 << i)) {                            // the mask is RE-READ every iteration
//           obj = 0x005444A0(this, i);                           // thiscall RET 4
//           v   = [this + 0xA0 + 4*i];                           // read AFTER the call (`mov ecx,[edi]`)
//           obj->vf209(v, 1);                                    // `push 1 ; push ecx ; call [edx+0x344]`: slot 0x344/4 = 209, two stack arguments (popped by the callee)
//       }
// EAX at the ret: EAX = 1 << i at the last test (bit 12 clear), else the RESULT of the last slot-209 call, whose EAX AT THE CALL is the object pointer (callee-EAX rule: preload thunk
// `Vt209Eax`, the lab mock is a naked pass-through that sometimes returns its entry EAX). Receiver class of slot 209 unknown (slot 209 [0,1,2] in the wide set: `receiver unknown slot 209`).
// pad 0054FF1D (3 bytes `lea ecx,[ecx]`, loop alignment) is not reproduced.
// Verified in the function lab (tests/lab/FUN_0054ff10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"
#include "h2/mem.h"

namespace h2::impl {

namespace {
// __stdcall(obj, v): the original's registers at the call (ECX = obj, EAX = obj, EDX = [obj] the vtable), then `push 1 ; push v ; call [edx+0x344]`.
__declspec(naked) uint32_t __stdcall FUN_0054ff10_Vt209Eax(uint32_t /*obj*/, uint32_t /*v*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        push 1
        push dword ptr [esp + 12]
        call dword ptr [edx + 344h]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0054ff10(void* self, void* /*edx*/) {
    uint32_t eax = 0;
    for (uint32_t i = 0; i < 13; ++i) {
        eax = 1u << i;
        if (h2::rd<uint32_t>(self, 0x9C) & eax) {
            void* const obj = h2::callThis<void*>(0x005444A0, self, i);
            const uint32_t v = h2::rd<uint32_t>(self, 0xA0 + 4 * i);
            eax = FUN_0054ff10_Vt209Eax(static_cast<uint32_t>(reinterpret_cast<uintptr_t>(obj)), v);
        }
    }
    return eax;
}

} // namespace h2::impl
