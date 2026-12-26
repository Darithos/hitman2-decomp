// FUN_00410c30 -- 0x00410C30 -- vtable method (slot 22 of the class with vtable 0x0063BB68; data xrefs 0x0063BBC0 and 0x0063BC90): look up the sub-object `which = 2, index = a1` with
// 0x00410780 and read property 0x50000 from it through vf6 into a byte; returns that byte.
//
//   uint8_t __thiscall FUN_00410c30(void* this, uint32_t a1);   // RET 4; AL = the byte, EAX bits 8..31 = the vf6 result's (callee-EAX), 0 when there is no sub-object
//
//   obj = 0x00410780(this /*ECX, passed through unchanged*/, 2, a1);          // __thiscall, RET 8
//   if (obj == 0) return 0;                                                    // `xor al,al` with EAX already 0: all of EAX = 0
//   *(u8*)&a1 = 0;                                                             // `mov byte ptr [esp+0xc],0`: the low byte of THIS function's argument slot is the out variable
//   obj.vf6(0x50000, &a1);                                                     // call [vt+0x18], two stack arguments (callee pops 8); it may write 1 or 4 bytes through the pointer
//   return (r & 0xFFFFFF00) | *(u8*)&a1;                                      // `mov al,[esp+4]`: AL = the byte read back, EAX bits 8..31 = the vf6 result r
//
// The out variable is the original's own argument slot (4 bytes, only its low byte cleared before the call: the other 3 bytes keep the caller's argument bytes and are visible to
// the callee). Callee-EAX (R1): EAX at the vf6 call is obj (`mov ecx,eax`); the receiver class is unknown, so the call goes through a naked thunk loading ECX = EAX = obj, EDX = vtable
// like the original, and the lab mock sometimes returns without writing EAX. ARITY of vf6 (2 stack args) inferred from the original (no cleanup after the call).
// Verified in the function lab (tests/lab/FUN_00410c30.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,[eax] ; lea ecx,[esp+4] ; push ecx ; push 0x50000 ; mov ecx,eax ; (mov byte ptr [esp+0xc],0 is done by the caller of the thunk) ; call [edx+0x18]
__declspec(naked) uint32_t __stdcall C30_CallV6(void* /*obj*/, uint32_t /*msg*/, void* /*out*/) {
    __asm {
        mov  eax, [esp + 4]
        mov  edx, [eax]
        push dword ptr [esp + 12]
        push dword ptr [esp + 12]
        mov  ecx, eax
        call dword ptr [edx + 0x18]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00410c30(void* self, void* /*edx*/, uint32_t a1) {
    void* const obj = h2::callThis<void*>(0x00410780, self, 2u, a1);
    if (obj == nullptr) return 0u;
    uint32_t slot = a1 & 0xFFFFFF00u;                       // the argument slot with its low byte cleared
    const uint32_t r = C30_CallV6(obj, 0x50000u, &slot);
    return (r & 0xFFFFFF00u) | (slot & 0xFFu);
}

} // namespace h2::impl
