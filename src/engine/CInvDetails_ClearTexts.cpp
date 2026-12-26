// CInvDetails_ClearTexts -- 0x005470E0 -- (invdetails.cpp) clear the text windows of the item-details panel: 8 object pointers at this+0x20..0x3C and 6 at this+0x40..0x54 get the
// same virtual call with the string 0x006A537C.
//
//   uint32_t __thiscall CInvDetails_ClearTexts(void* this);     // plain RET, no stack argument (callers: `mov ecx,esi ; call`, CloseItemView 0x00546323, RefreshItemView 0x00545BFA);
//                                                               // EAX = the result of the LAST call (loop pass 7, first call), see below
//
//   for (i = 0; i < 8; ++i) {
//       this[0x20 + 4*i]->vf149(0x006A537C);                    // call [vt+0x254], one stack argument popped by the callee, ECX = the object
//       if (i < 6) this[0x40 + 4*i]->vf149(0x006A537C);         // the pointer is re-read after the first call
//   }
//   return EAX of the last call;
//
// Callee-EAX (R1): the receivers are pointers loaded from `this` (any class), so the result of the last call (pass 7 has no second call) reaches EAX unchanged and a callee may return
// without writing EAX. The first call of a pass has EAX = the object's vtable pointer (`mov eax,[ecx]`), the second call has EAX = the first call's result (`mov edx,[ecx]` only):
// both go through naked thunks that load ECX/EAX/EDX like the original. Slot 149 = displacement 0x254 / 4, read from the call itself (the receivers are loaded pointers: no stored
// vtable to name). The callee's RET 4 is inferred from the caller doing no clean-up.
// Verified in the function lab (tests/lab/CInvDetails_ClearTexts.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push arg ; call [eax+0x254]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall ClearTexts_CallA(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x254]
        ret  8
    }
}
// mov ecx,obj ; mov edx,[ecx] ; push arg ; call [edx+0x254]   (EAX = the previous call's result at the call)
__declspec(naked) uint32_t __stdcall ClearTexts_CallB(void* /*obj*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 12]
        mov  edx, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0x254]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CInvDetails_ClearTexts(void* self, void* /*edx*/) {
    uint32_t r = 0;
    for (uint32_t i = 0; i < 8; ++i) {
        r = ClearTexts_CallA(h2::rdp(self, 0x20 + 4 * i), 0x006A537Cu);
        if (i < 6) r = ClearTexts_CallB(h2::rdp(self, 0x40 + 4 * i), 0x006A537Cu, r);
    }
    return r;
}

} // namespace h2::impl
