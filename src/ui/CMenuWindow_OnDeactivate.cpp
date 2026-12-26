// CMenuWindow_OnDeactivate -- 0x0054C580 -- (mainmenu.cpp) vtable method of CMenuWindow and its subclasses (about 30 data references, first 0x00659BA4): send the message 0x110 / 0 to
// this through vf23 (slot at +0x5C) and return its result.
//
//   uint32_t __thiscall CMenuWindow_OnDeactivate(void* this);   // plain RET, no stack argument; EAX = the result of the call, see below
//
//   return this->vf23(0x110, 0);                                // `mov eax,[ecx] ; push 0 ; push 0x110 ; call [eax+0x5c]` : two stack arguments popped by the callee, ECX = this
//
// Callee-EAX (R1): the result of the call is EAX at the ret, the slot target is the receiver class's own (subclasses override it) and may return without writing EAX; EAX at the call is
// this's vtable pointer (`mov eax,[ecx]`): the call goes through a naked preload thunk. Slot 23 = displacement 0x5C / 4. The callee's RET 8 is inferred from the function doing no clean-up
// after pushing two arguments. No direct caller (vtable slots only): the convention comes from the asm (ECX = this, no stack argument).
// Verified in the function lab (tests/lab/CMenuWindow_OnDeactivate.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](this) ; mov eax,[ecx] ; push 0 ; push 0x110 ; call [eax+0x5C]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall OnDeactivate_Call(void* /*obj*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push 0
        push 0x110
        call dword ptr [eax + 0x5C]
        ret  4
    }
}
} // namespace

uint32_t __fastcall CMenuWindow_OnDeactivate(void* self, void* /*edx*/) {
    return OnDeactivate_Call(self);
}

} // namespace h2::impl
