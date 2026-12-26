// FUN_005b90b0 -- 0x005B90B0 -- typed element getter (dword): r = this->vf15(a1) (a pointer to the element), return *(uint32_t*)r.
//
//   uint32_t __thiscall FUN_005b90b0(void* this, uint32_t a1);      // RET 4; vtable slot only (0x0065F5B8), no direct caller
//
//   r = this.vf15(a1);                    // call [vt+0x3C], ECX = this, one stack argument (the slot pops 4); EAX at the call = the vtable pointer (`mov eax,[ecx]`)
//   return [r];                           // `mov eax,[eax]`: all of EAX
//
// Callee-EAX (R1): the pointer used for the final load is whatever the slot leaves in EAX, and a virtual callee may return without writing it (then it is the vtable pointer), so the call
// goes through a naked thunk that loads ECX / EAX like the original (the lab mock sometimes leaks its entry EAX; the load then reads the first dword of the vtable).
// Verified in the function lab (tests/lab/FUN_005b90b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push a1 ; call [eax+0x3C]   (EAX = the vtable pointer at the call; the callee pops 4)
__declspec(naked) uint32_t __stdcall FUN_005b90b0_CallVf15(void* /*obj*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 3Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_005b90b0(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t r = FUN_005b90b0_CallVf15(self, a1);
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 0);
}

} // namespace h2::impl
