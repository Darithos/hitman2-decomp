// FUN_004b2230 -- 0x004B2230 -- AnimSequence helper (called from 0x004B2250): look a1 up in the REFTAB at this+0x92 and return the second dword of the entry found (0 when none).
//
//   uint32_t __thiscall FUN_004b2230(void* this, uint32_t a1);   // RET 4; EAX = [r+4], or 0 when r == 0
//
//   tbl = *(void**)(this + 0x92);                      // the REFTAB built in the routine's constructor (0x005ADE50, vtable 0x0063B530)
//   r = tbl.vf11(a1);                                  // call [vt+0x2C], one stack argument (REFTAB slot 11 = 0x005AE130, RET 4: finds the entry, 0 when absent)
//   return r ? *(uint32_t*)(r + 4) : 0;                // `test eax,eax ; jz -> xor eax,eax` / `mov eax,[eax+4]`: both write all of EAX
//
// Convention: ECX read first, RET 4, the only caller (0x004B22FE in 0x004B2250) passes `this` in ECX and one stack argument.
// Callee-EAX: the vf11 result reaches EAX (through the test and the load); the pointer is loaded from the object so any class' slot 11 could be called, and a callee that returns without
// writing EAX hands back the original's EAX at the call (the vtable pointer, `mov eax,[ecx]`): the call goes through a naked thunk that preloads it.
// Verified in the function lab (tests/lab/FUN_004b2230.cpp), full EAX, a pass-through mock for slot 11. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::rdp;

namespace {
// mov ecx,tbl ; mov eax,[ecx] ; push a1 ; call [eax+0x2C]      (EAX = the vtable pointer at the call; the callee pops a1)
__declspec(naked) uint32_t __stdcall F2230_Vf11(void* /*tbl*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 02Ch]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004b2230(void* self, void* /*edx*/, uint32_t a1) {
    void* const tbl = rdp(self, 0x92);
    const uint32_t r = F2230_Vf11(tbl, a1);
    if (r != 0u) return rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(r)), 4);
    return 0u;
}

} // namespace h2::impl
