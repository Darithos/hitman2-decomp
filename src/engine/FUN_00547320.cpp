// FUN_00547320 -- 0x00547320 -- (invdetails.cpp) call vf48 with one argument on the 6 object pointers at this+0x40..0x54 of CInvDetails (a Show/Hide-style call on the free-text windows;
// the sibling of CInvDetails_HideTexts without the first row). Callers: FillItemDetails 0x00546744 and 0x00546999 (`push 1 ; mov ecx,ebp ; call`).
//
//   uint32_t __thiscall FUN_00547320(void* this, uint32_t a1);     // RET 4; EAX = the result of the LAST call (the 6th), see below
//
//   for (i = 0; i < 6; ++i) this[0x40 + 4*i]->vf48(a1);            // call [vt+0xC0], one stack argument popped by the callee, ECX = the object; a1 is read once (kept in EBX)
//   return EAX of the last call;
//
// Callee-EAX (R1): every call has EAX = the object's vtable pointer (`mov eax,[ecx]`); the receivers are loaded pointers (any class), the last result reaches EAX unchanged and may be
// a leaked entry EAX: the call goes through a naked thunk. Slot 48 = displacement 0xC0 / 4 (loaded receivers: no stored vtable to name). The callee's RET 4 is inferred from the
// caller doing no clean-up. The original keeps a1 in EBX (saved/restored: the lab checks callee-saved registers).
// Verified in the function lab (tests/lab/FUN_00547320.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push arg ; call [eax+0xC0]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F7320_Call(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0xC0]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00547320(void* self, void* /*edx*/, uint32_t a1) {
    uint32_t r = 0;
    for (uint32_t i = 0; i < 6; ++i) r = F7320_Call(h2::rdp(self, 0x40 + 4 * i), a1);
    return r;
}

} // namespace h2::impl
