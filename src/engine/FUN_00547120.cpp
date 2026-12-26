// FUN_00547120 -- 0x00547120 -- (invdetails.cpp) run the same virtual call with the string 0x006A537C on the 6 object pointers at this+0x40..0x54 (the free-text windows of CInvDetails;
// the sibling of CInvDetails_ClearTexts without the first row). Only caller: SetFreeTexts 0x00547199 (`mov ecx,esi ; call`).
//
//   uint32_t __thiscall FUN_00547120(void* this);        // plain RET, no stack argument; EAX = the result of the LAST call (the 6th), see below
//
//   for (i = 0; i < 6; ++i) this[0x40 + 4*i]->vf149(0x006A537C);       // call [vt+0x254], one stack argument popped by the callee, ECX = the object
//   return EAX of the last call;
//
// The first two bytes of the loop are an `lea ebx,[ebx]` alignment filler inside the function (it changes nothing). Callee-EAX (R1): every call has EAX = the object's vtable pointer
// (`mov eax,[ecx]`), the receivers are loaded pointers (any class) so the last result reaches EAX unchanged and may be a leaked entry EAX: the call goes through a naked thunk.
// Slot 149 = displacement 0x254 / 4 (loaded receivers: no stored vtable to name). The callee's RET 4 is inferred from the caller doing no clean-up.
// Verified in the function lab (tests/lab/FUN_00547120.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push arg ; call [eax+0x254]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F7120_Call(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x254]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_00547120(void* self, void* /*edx*/) {
    uint32_t r = 0;
    for (uint32_t i = 0; i < 6; ++i) r = F7120_Call(h2::rdp(self, 0x40 + 4 * i), 0x006A537Cu);
    return r;
}

} // namespace h2::impl
