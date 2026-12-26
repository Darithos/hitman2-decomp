// FUN_0051cbe0 -- 0x0051CBE0 -- ZHITMAN2 method (zhitman2.cpp; two callers in ControlWeapon, 0x0051CA56 and 0x0051CB17): compute the fire aim position and hand it to this's virtual slot 290 together with
// a 0.1f scale and a by-value 16-byte record {0, 0, 0, -1}.
//
//   uint32_t __thiscall FUN_0051cbe0(void* this);   // plain RET, no stack argument; EAX = the slot-290 result in full
//
//   V[3];                                           // 12 bytes of local frame (`sub esp,0xC`), the output of the next two calls
//   0x0051CC40(this /*ECX*/, V);                    // ZHITMAN2_GetFireAimPos, __thiscall, RET 4
//   this->vf36(V);                                  // call [vt+0x90] (vtable read after the call above), one stack argument = the address of V (RET 4); result dead
//   this->vf290(V, 0.1f (0x3DCCCCCD), 0, 0, 0, -1); // call [vt+0x488] (vtable re-read after vf36): SIX stack arguments (the address of V on top, then 0.1f, then the four dwords of the 16-byte record the
//                                                   // original builds with `sub esp,0x10` and pushes by value: 0, 0, 0, 0xFFFFFFFF), RET 0x18; EAX = 0 at the call (xor eax,eax)
//   return <vf290 result>;                          // EAX = the last call's EAX; nothing writes EAX afterwards
//
// R2: the original's frame holds exactly the 12 bytes of V (callees write 3 floats into it). The lab mocks log the VALUES behind the pointer. Callee-EAX (R1): vf290 is of an unknown class: naked preload
// thunk (ECX = this, EAX = 0, the six arguments in order); 0x0051CC40 and vf36 results are dead.
// Slots: 0x90 = 36 and 0x488 = 290 on this's own vtable (stored by its constructor).
// Verified in the function lab (tests/lab/FUN_0051cbe0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov edx,vt ; xor eax,eax ; push -1 ; push 0 ; push 0 ; push 0 ; push 0x3DCCCCCD ; push &V ; mov ecx,this ; call [edx+0x488]      (the callee pops 24 bytes)
__declspec(naked) uint32_t __stdcall F51CBE0_Call488(void* /*self*/, uint32_t /*vt*/, void* /*v*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  edx, [esp + 8]
        xor  eax, eax
        push -1
        push 0
        push 0
        push 0
        push 0x3DCCCCCD
        push dword ptr [esp + 32]
        call dword ptr [edx + 0x488]
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0051cbe0(void* self, void* /*edx*/) {
    uint32_t V[3];
    h2::callThis<uint32_t>(0x0051CC40, self, V);
    h2::vcall<uint32_t>(self, 36, V);
    const uint32_t vt = h2::rd<uint32_t>(self, 0);
    return F51CBE0_Call488(self, vt, V);
}

} // namespace h2::impl
