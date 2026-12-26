// FUN_00410bd0 -- 0x00410BD0 -- vtable method (slot 19 of the class with vtable 0x0063BB68; data xrefs 0x0063BBB4 and 0x0063BC84): look up the sub-object `which = 2, index = a1` with
// 0x00410780 and, when there is one, send it the message 0x40004 with the value 0 (vf7). Returns whether the sub-object existed.
//
//   uint32_t __thiscall FUN_00410bd0(void* this, uint32_t a1);   // RET 4
//
//   obj = 0x00410780(this /*ECX, passed through unchanged*/, 2, a1);          // __thiscall, RET 8
//   if (obj == 0) return 0;                                                    // `xor al,al` with EAX already 0: all of EAX = 0
//   obj.vf7(0x40004, 0);                                                       // call [vt+0x1c], two stack arguments (callee pops 8)
//   return (r & 0xFFFFFF00) | 1;                                               // `mov al,1`: EAX bits 8..31 = the vf7 result r (callee-EAX: the thunk preloads EAX = ECX = obj)
//
// Callee-EAX (R1): see FUN_00410b50: the receiver class is unknown, the call goes through a naked thunk loading ECX = EAX = obj, EDX = vtable. ARITY of vf7 (2 stack args) inferred
// from the original (no cleanup after the call).
// Verified in the function lab (tests/lab/FUN_00410bd0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[eax] ; push 0 ; push 0x40004 ; mov ecx,eax ; call [edx+0x1c]     (EAX = ECX = obj, EDX = vtable)
__declspec(naked) uint32_t __stdcall BD0_CallV7(void* /*obj*/, uint32_t /*msg*/, uint32_t /*val*/) {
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

uint32_t __fastcall FUN_00410bd0(void* self, void* /*edx*/, uint32_t a1) {
    void* const obj = h2::callThis<void*>(0x00410780, self, 2u, a1);
    if (obj == nullptr) return 0u;
    const uint32_t r = BD0_CallV7(obj, 0x40004u, 0u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
