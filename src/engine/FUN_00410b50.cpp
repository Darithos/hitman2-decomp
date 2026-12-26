// FUN_00410b50 -- 0x00410B50 -- vtable method (slot 18 of the class with vtable 0x0063BB68; data xrefs 0x0063BBB0 and 0x0063BC80): look up the sub-object `which = 2, index = a1` with 0x00410780 and,
// when there is one, send it the message 0x40000 with a pointer to the second argument (vf7). Returns whether the sub-object existed.
//
//   uint32_t __thiscall FUN_00410b50(void* this, uint32_t a1, uint32_t a2);   // RET 8
//
//   obj = 0x00410780(this /*ECX, passed through unchanged*/, 2, a1);          // __thiscall, RET 8: first C argument 2 (the selector), second a1 (the index)
//   if (obj == 0) return 0;                                                    // `xor al,al` with EAX already 0 (the test result): all of EAX = 0
//   obj.vf7(0x40000, &a2);                                                     // call [vt+0x1c], two stack arguments (the callee pops 8); the pointer is to THIS function's argument slot a2
//   return (r & 0xFFFFFF00) | 1;                                               // `mov al,1`: only AL is written, EAX bits 8..31 = the vf7 result r (callee-EAX, below)
//
// Callee-EAX (R1): the final `mov al,1` keeps EAX bits 8..31 from the vf7 call, and EAX at that call is obj (`mov ecx,eax` does not change it). The receiver's class is not known (the
// object comes out of a container), so the call goes through a naked thunk that loads ECX = EAX = obj and EDX = the vtable like the original, and the lab mock sometimes returns without
// writing EAX. ARITY of vf7 (2 stack args) is inferred from the original: no cleanup after the call, so the target pops 8 (the receiver class was not identified).
// Verified in the function lab (tests/lab/FUN_00410b50.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[eax] ; lea ecx,[esp+8] ; push ecx ; push 0x40000 ; mov ecx,eax ; call [edx+0x1c]     (EAX = ECX = obj, EDX = vtable)
__declspec(naked) uint32_t __stdcall B50_CallV7(void* /*obj*/, uint32_t /*msg*/, void* /*arg*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        mov  ecx, eax
        call dword ptr [edx + 0x1c]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00410b50(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    void* const obj = h2::callThis<void*>(0x00410780, self, 2u, a1);
    if (obj == nullptr) return 0u;
    const uint32_t r = B50_CallV7(obj, 0x40000u, &a2);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
