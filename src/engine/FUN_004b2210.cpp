// FUN_004b2210 -- 0x004B2210 -- AnimSequence helper (called from 0x004B2250): add a1 to the REFTAB at this+0x92 and store a2 into the entry that the add returns.
//
//   uint32_t __thiscall FUN_004b2210(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = the result of the vf1 call (the entry pointer)
//
//   tbl = *(void**)(this + 0x92);                      // the REFTAB built in the routine's constructor (0x005ADE50, vtable 0x0063B530)
//   r = tbl.vf1(a1);                                   // call [vt+4], one stack argument (REFTAB slot 1 = 0x005ADEC0, RET 4, returns the entry pointer in EAX)
//   *(uint32_t*)r = a2;                                // `mov ecx,[esp+8] ; mov [eax],ecx` (a2 is the SECOND stack argument: the callee pops its 4 bytes first)
//   return r;
//
// Convention: ECX read first, RET 8, the only caller (0x004B248C in 0x004B2250) passes `this` in ECX and two stack arguments.
// EAX AT THE RET: the vf1 result, untouched (`mov [eax],ecx` does not change EAX). The callee may be any class' slot 1 (the pointer is loaded from the object), and an override could
// return without writing EAX, so the call goes through a naked thunk that enters it with the original's EAX (the vtable pointer, `mov eax,[ecx]`).
// Verified in the function lab (tests/lab/FUN_004b2210.cpp), full EAX, a pass-through mock for slot 1. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,tbl ; mov eax,[ecx] ; push a1 ; call [eax+4]      (EAX = the vtable pointer at the call; the callee pops a1)
__declspec(naked) uint32_t __stdcall F2210_Vf1(void* /*tbl*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 4]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_004b2210(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    void* const tbl = rdp(self, 0x92);
    const uint32_t r = F2210_Vf1(tbl, a1);
    wr<uint32_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(r)), 0, a2);
    return r;
}

} // namespace h2::impl
