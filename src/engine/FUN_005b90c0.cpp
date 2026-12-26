// FUN_005b90c0 -- 0x005B90C0 -- typed element getter (float): r = this->vf15(a1) (a pointer to the element), return *(float*)r in ST0.
//
//   float __thiscall FUN_005b90c0(void* this, uint32_t a1);         // RET 4; vtable slot only (0x0065F5BC), no direct caller
//
//   r = this.vf15(a1);                    // call [vt+0x3C], ECX = this, one stack argument (the slot pops 4); EAX at the call = the vtable pointer (`mov eax,[ecx]`)
//   return *(float*)r;                    // `fld dword ptr [eax]`: the result is in ST0 (a signalling NaN comes out quieted, as FLD m32 does it); EAX is left = r
//
// Callee-EAX (R1): the pointer used for the load is whatever the slot leaves in EAX, and a virtual callee may return without writing it (then it is the vtable pointer), so the call goes
// through a naked thunk that loads ECX / EAX like the original (the lab mock sometimes leaks its entry EAX; the load then reads the first dword of the vtable). EAX itself is not part of
// the result of a float function.
// Verified in the function lab (tests/lab/FUN_005b90c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,obj ; mov eax,[ecx] ; push a1 ; call [eax+0x3C]   (EAX = the vtable pointer at the call; the callee pops 4)
__declspec(naked) uint32_t __stdcall FUN_005b90c0_CallVf15(void* /*obj*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 3Ch]
        ret  8
    }
}
} // namespace

float __fastcall FUN_005b90c0(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t r = FUN_005b90c0_CallVf15(self, a1);
    return h2::rd<float>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 0);
}

} // namespace h2::impl
