// FUN_005b90f0 -- 0x005B90F0 -- typed element getter (byte): r = this->vf15(a1) (a pointer to the element), return *(uint8_t*)r in AL.
//
//   uint32_t __thiscall FUN_005b90f0(void* this, uint32_t a1);      // RET 4; vtable slot only (0x0065F5C8), no direct caller
//
//   r = this.vf15(a1);                    // call [vt+0x3C], ECX = this, one stack argument (the slot pops 4); EAX at the call = the vtable pointer (`mov eax,[ecx]`)
//   al = *(uint8_t*)r ;                   // `mov al,byte ptr [eax]`: only AL is written
//   return (r & 0xFFFFFF00) | al ;        // EAX bits 8..31 stay the pointer the slot returned (or the vtable pointer when it returned without writing EAX)
//
// Callee-EAX (R1): see above, the call goes through a naked thunk that loads ECX / EAX like the original (the lab mock sometimes leaks its entry EAX, sometimes writes only AL).
// Verified in the function lab (tests/lab/FUN_005b90f0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push a1 ; call [eax+0x3C]   (EAX = the vtable pointer at the call; the callee pops 4)
__declspec(naked) uint32_t __stdcall FUN_005b90f0_CallVf15(void* /*obj*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 3Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005b90f0(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t r = FUN_005b90f0_CallVf15(self, a1);
    const uint8_t al = h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 0);
    return (r & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
