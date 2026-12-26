// FUN_005cb8a0 -- 0x005CB8A0 -- destroy the object owned at this+0x14: `if (this->owned) owned->vf0(1)` (scalar deleting destructor with the delete flag).
//
//   uint32_t __thiscall FUN_005cb8a0(void* this);        // plain RET, no stack argument (callers 0x004E0C49, 0x004E527B, 0x004E5BA0, 0x004C92B5, Unwind@006318D0: `mov ecx,edi ; call`, EAX unused afterwards)
//
//   o = [this+0x14] ; if (o == 0) return ; EAX = [o] (vtable) ; push 1 ; call [EAX] ; return ;
// EAX AT THE RET: null path -> the caller's EAX unchanged (`entryEax`, the hook stub passes it in EDX); otherwise the callee's EAX: the original had EAX = the vtable pointer when it
// called (`mov eax,[ecx]`), so a callee that returns without writing EAX hands that back. The call goes through a naked thunk that loads ECX/EAX/the argument like the original.
// Verified in the function lab (tests/lab/FUN_005cb8a0.cpp), full EAX compared (EaxThunk for the null path). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+4](obj) ; mov eax,[ecx] ; push 1 ; call [eax]      (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F5cb8a0_CallDtor(void* /*obj*/) {
    __asm {
        mov   ecx, dword ptr [esp + 4]
        mov   eax, dword ptr [ecx]
        push  1
        call  dword ptr [eax]
        ret   4
    }
}
} // namespace

uint32_t __fastcall FUN_005cb8a0(void* self, uint32_t entryEax) {
    void* const owned = h2::rdp(self, 0x14);
    if (owned == nullptr) return entryEax;
    return F5cb8a0_CallDtor(owned);
}

} // namespace h2::impl
