// ZLNKWHANDS::vf322 -- 0x00481420 -- vf3(this) of the embedded sub-object at this+0x374.
//
//   uint32_t __thiscall ZLNKWHANDS_vf322(ZLNKWHANDS* this);                                           // RET; EAX = whatever the sub-object's vf3 leaves in EAX (callers may use it)
//
// (this + 0x374).vf3(this);                                                                            // the sub-object is the `this` of the call; the vtable is the dword at this+0x374
// return the call's EAX;                                                                               // (It was `void` until 2026-10-11: the original ends in `call [edx+0xC]; ret`, so a caller that returns or tests this function's EAX saw junk.)
//
// EAX AT THE RET: the original does `mov eax,ecx` first and calls with EAX = this still in the register; its EAX at the RET is the callee's. A callee that returns without
// writing EAX would hand `this` back, and a C++ call cannot choose EAX: the call goes through a small naked thunk that loads ECX (the sub-object), EAX (= this) and the one stack
// argument (= this) exactly as the original does (ZLNKWHANDS_vf322_CallEax1). (The sub-object's real vf3, 0x00480440, overwrites EAX first thing; the thunk keeps the
// behaviour identical for any other class that could sit in that slot.)
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf322.cpp), full EAX compared. Hooked in the played set.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- an original __thiscall method with ONE stack argument (the callee pops it, RET 4) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf322_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf322(void* self, void* /*edx*/) {
    uint8_t* const sub = static_cast<uint8_t*>(self) + 0x374;
    const uint32_t* const vt = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(rd<uint32_t>(sub, 0)));     // mov edx,[eax+0x374]
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    return ZLNKWHANDS_vf322_CallEax1(vt[3], static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sub)), me, me);       // lea ecx,[eax+0x374] ; push eax ; call [edx+0xC]
}

} // namespace h2::impl
