// FUN_00410c00 -- 0x00410C00 -- non-virtual method of the same family as FUN_00410b50: look up the sub-object `which = 2, index = a1` with 0x00410780 and, when there is one, send
// it the message 0x40005 with a pointer to the second argument (vf7). Returns whether the sub-object existed.
//
//   uint32_t __thiscall FUN_00410c00(void* this, uint32_t a1, uint32_t a2);   // RET 8; callers: FUN_005519A0 (0x00551A0A: `mov ecx,[0x006A8C68] ; push 2 ; push 0 ; call`), FUN_00551AA0
//
//   obj = 0x00410780(this /*ECX, passed through unchanged*/, 2, a1);          // __thiscall, RET 8
//   if (obj == 0) return 0;                                                    // `xor al,al` with EAX already 0: all of EAX = 0
//   obj.vf7(0x40005, &a2);                                                     // call [vt+0x1c], two stack arguments (callee pops 8); the pointer is to THIS function's argument slot a2
//   return (r & 0xFFFFFF00) | 1;                                               // `mov al,1`: EAX bits 8..31 = the vf7 result r (callee-EAX: the thunk preloads EAX = ECX = obj)
//
// Callee-EAX (R1): see FUN_00410b50: the receiver class is unknown, the call goes through a naked thunk loading ECX = EAX = obj, EDX = vtable. ARITY of vf7 (2 stack args) inferred
// from the original (no cleanup after the call).
// Verified in the function lab (tests/lab/FUN_00410c00.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[eax] ; lea ecx,[esp+8] ; push ecx ; push 0x40005 ; mov ecx,eax ; call [edx+0x1c]     (EAX = ECX = obj, EDX = vtable)
__declspec(naked) uint32_t __stdcall C00_CallV7(void* /*obj*/, uint32_t /*msg*/, void* /*arg*/) {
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

uint32_t __fastcall FUN_00410c00(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    void* const obj = h2::callThis<void*>(0x00410780, self, 2u, a1);
    if (obj == nullptr) return 0u;
    const uint32_t r = C00_CallV7(obj, 0x40005u, &a2);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
