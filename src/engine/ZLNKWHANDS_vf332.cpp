// ZLNKWHANDS::vf332 -- 0x00481A80 -- forward seven arguments to vf7 of the embedded sub-object at this+0x30C, adding `this` as a leading argument.
//
//   uint32_t __thiscall ZLNKWHANDS_vf332(ZLNKWHANDS* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7);   // RET 0x1C; EAX = the sub-object's vf7 result
//
// return (this + 0x30C).vf7(this, a1, a2, a3, a4, a5, a6, a7);                                       // the sub-object is the `this` of the call; the callee pops all eight stack dwords
// (The original copies a4..a7 into a 16-byte block at the bottom of its frame so they sit directly below a1..a3 and `this` as the callee's last four arguments.)
// (It was `void` until 2026-10-11: the original ends in `call [edx+0x1C]; pop edi; pop esi; ret 0x1C`, so a caller that returns or tests this function's EAX saw junk.)
//
// EAX AT THE RET: the original does `mov eax,ecx` before the call and calls with EAX = this still in the register; its EAX at the RET is the callee's. A callee that returns
// without writing EAX would hand `this` back, and a C++ call cannot choose EAX: the call goes through a naked thunk that loads ECX (the sub-object), EAX (= this) and pushes the
// eight dwords exactly as the original does (ZLNKWHANDS_vf332_CallEax8). (The sub-object's real vf7, 0x004800A0, overwrites EAX first thing; the thunk keeps the behaviour
// identical for any other class that could sit in that slot.)
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf332.cpp), full EAX compared. Not hooked into the game.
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
// mov ecx, ecxv ; mov eax, eaxIn ; push a7..a0 ; call fn   -- an original __thiscall method with EIGHT stack arguments (the callee pops them, RET 0x20) that may return without writing EAX.
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf332_CallEax8(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3,
                                                               uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    __asm {
        push dword ptr [esp + 44]       // a7   (each push moves ESP down by 4, so the same displacement picks the next lower argument)
        push dword ptr [esp + 44]       // a6
        push dword ptr [esp + 44]       // a5
        push dword ptr [esp + 44]       // a4
        push dword ptr [esp + 44]       // a3
        push dword ptr [esp + 44]       // a2
        push dword ptr [esp + 44]       // a1
        push dword ptr [esp + 44]       // a0
        mov  edx, [esp + 36]            // fn
        mov  ecx, [esp + 40]            // ecxv
        mov  eax, [esp + 44]            // eaxIn
        call edx
        ret  44
    }
}
} // namespace

uint32_t __fastcall ZLNKWHANDS_vf332(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7) {
    uint8_t* const sub = static_cast<uint8_t*>(self) + 0x30C;
    const uint32_t* const vt = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(rd<uint32_t>(sub, 0)));     // mov edx,[eax+0x30C]
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    return ZLNKWHANDS_vf332_CallEax8(vt[7], static_cast<uint32_t>(reinterpret_cast<uintptr_t>(sub)), me, me, a1, a2, a3, a4, a5, a6, a7);   // lea ecx,[eax+0x30C] ; push ... ; push eax ; call [edx+0x1C]
}

} // namespace h2::impl
