// FUN_00551580 -- 0x00551580 -- optionsmenu.cpp (options menu; same body as CSoundMenu_RestoreValues 0x00550200 with the mask / value table one byte later): for each of the 7 option slots i whose bit is set in the dword mask this+0x9D, fetch the slider object of that
// slot (0x005444A0, __thiscall(this, i), RET 4) and call its virtual method at +0x344 (slot 209) with (saved value this+0xA1+4*i, 1).
//
//   uint32_t __thiscall FUN_00551580(void* this);   // plain RET, no stack argument; EAX = the result of the last executed slot call, or 1<<6 = 0x40 when bit 6 of the mask is clear
//
//   for (i = 0; i < 7; ++i) { eax = 1 << i; if (this[0x9D] & eax) { obj = f5444A0(this, i); eax = obj->vf209(this[0xA1 + 4*i], 1); } }  return eax;
//
// Callee-EAX rule: the result of the virtual call reaches EAX, and EAX at the call is `obj` (the 0x005444A0 result, still in EAX after `mov ecx,eax`), so the call goes through a naked preload
// thunk (EAX = obj, ECX = obj, edx = vtable); the lab mock is a naked pass-through. 0x005444A0 writes EAX in full on both exits (`xor eax,eax` / `mov eax,esi`). The mask is re-read on
// every iteration (a memory operand of `test`), the saved value after the 0x005444A0 call. The vtable slot is read from the object returned by 0x005444A0, not from this (class unknown: the
// slider objects of the menu); no vtable data exists for this class, so the arity (two stack arguments, RET 8) is read from the pushes.
// pad 0x0055158D (3 bytes `lea ecx,[ecx]`, executed on the fall-through into the loop head) is not reproduced.
// Verified in the function lab (tests/lab/FUN_00551580.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx,eax(obj) ; mov edx,[eax] ; push 1 ; push val ; call [edx+0x344]   (EAX = obj at the call)
__declspec(naked) uint32_t __stdcall FUN_00551580_Call(void* /*obj*/, uint32_t /*val*/) {
    __asm {
        mov  ecx, dword ptr [esp + 4]
        mov  eax, ecx
        mov  edx, dword ptr [ecx]
        push 1
        push dword ptr [esp + 12]
        call dword ptr [edx + 0x344]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00551580(void* self, void* /*edx*/) {
    uint32_t eax = 0u;
    for (uint32_t i = 0; i < 7u; ++i) {
        eax = 1u << i;
        if (h2::rd<uint32_t>(self, 0x9Du) & eax) {
            void* const obj = h2::callThis<void*>(0x005444A0u, self, i);
            const uint32_t val = h2::rd<uint32_t>(self, 0xA1u + 4u * i);
            eax = FUN_00551580_Call(obj, val);
        }
    }
    return eax;
}

} // namespace h2::impl
