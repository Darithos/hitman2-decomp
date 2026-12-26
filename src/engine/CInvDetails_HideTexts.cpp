// CInvDetails_HideTexts -- 0x00547350 -- (invdetails.cpp) call vf48 with one argument on the 8 object pointers at this+0x20..0x3C and the 6 at this+0x40..0x54 of CInvDetails (same
// shape as CInvDetails_ClearTexts with slot 48 and a caller-supplied argument). Callers: CloseItemView 0x0054632C (`push 1`), FillItemDetails 0x0054669E (`push 0`).
//
//   uint32_t __thiscall CInvDetails_HideTexts(void* this, uint32_t a1);     // RET 4; EAX = the result of the LAST call (pass 7, first call), see below
//
//   for (i = 0; i < 8; ++i) {
//       this[0x20 + 4*i]->vf48(a1);                             // call [vt+0xC0], one stack argument popped by the callee, ECX = the object; a1 is read once (kept in EBX)
//       if (i < 6) this[0x40 + 4*i]->vf48(a1);                  // the pointer is re-read after the first call
//   }
//   return EAX of the last call;
//
// Callee-EAX (R1): as CInvDetails_ClearTexts: the first call of a pass has EAX = the object's vtable pointer (`mov eax,[ecx]`), the second call has EAX = the first call's result
// (`mov edx,[ecx]` only); the receivers are loaded pointers (any class): naked thunks load ECX/EAX/EDX like the original. Slot 48 = displacement 0xC0 / 4. The callee's RET 4 is
// inferred from the caller doing no clean-up. The original keeps a1 in EBX (saved/restored).
// Verified in the function lab (tests/lab/CInvDetails_HideTexts.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push arg ; call [eax+0xC0]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall HideTexts_CallA(void* /*obj*/, uint32_t /*arg*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0xC0]
        ret  8
    }
}
// mov ecx,obj ; mov edx,[ecx] ; push arg ; call [edx+0xC0]   (EAX = the previous call's result at the call)
__declspec(naked) uint32_t __stdcall HideTexts_CallB(void* /*obj*/, uint32_t /*arg*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 12]
        mov  edx, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [edx + 0xC0]
        ret  12
    }
}
} // namespace

uint32_t __fastcall CInvDetails_HideTexts(void* self, void* /*edx*/, uint32_t a1) {
    uint32_t r = 0;
    for (uint32_t i = 0; i < 8; ++i) {
        r = HideTexts_CallA(h2::rdp(self, 0x20 + 4 * i), a1);
        if (i < 6) r = HideTexts_CallB(h2::rdp(self, 0x40 + 4 * i), a1, r);
    }
    return r;
}

} // namespace h2::impl
