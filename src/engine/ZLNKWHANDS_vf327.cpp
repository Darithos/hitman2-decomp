// ZLNKWHANDS::vf327 -- 0x004814B0 -- fetch a sub-object (vf308), configure through vf324 on this and four calls on the sub-object.
//
//   uint32_t __thiscall ZLNKWHANDS_vf327(ZLNKWHANDS* this);                                                     // RET; EAX = the result of the LAST call (r.vf127), callers may use it
//
// r = this.vf308();  this.vf324(0, 1);  r.vf171(0, 0);  r.vf179(0, 0, 1);  return r.vf127(1);         // r is not checked for null
// (It was `void` until 2026-10-11: the original ends in `call [eax+0x1FC]; pop edi; pop esi; ret`, so a caller that returns or tests this function's EAX saw junk.)
//
// EAX AT THE RET: the result of r.vf127(1). The original loads EAX with r's vtable pointer (`mov eax,[esi]`) right before that call, so a callee that returns without writing EAX
// would hand that vtable pointer back; a C++ call cannot choose EAX, so the call goes through a small naked thunk that loads ECX (= r), EAX (= the vtable pointer, read once and
// used for the slot lookup like the original) and the one stack argument first (ZLNKWHANDS_vf327_CallEax1). The earlier calls' results are not used.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf327.cpp), full EAX compared. Not hooked into the game.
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
__declspec(naked) uint32_t __stdcall ZLNKWHANDS_vf327_CallEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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

uint32_t __fastcall ZLNKWHANDS_vf327(void* self, void* /*edx*/) {
    void* const r = h2::vcall<void*>(self, 308);
    h2::vcall<void>(self, 324, 0u, 1u);
    h2::vcall<void>(r, 171, 0u, 0u);
    h2::vcall<void>(r, 179, 0u, 0u, 1u);
    const uint32_t vtp = rd<uint32_t>(r, 0);                                                                         // mov eax,[esi]
    const uint32_t* const vt = reinterpret_cast<const uint32_t*>(static_cast<uintptr_t>(vtp));
    return ZLNKWHANDS_vf327_CallEax1(vt[127], static_cast<uint32_t>(reinterpret_cast<uintptr_t>(r)), vtp, 1u);      // push 1 ; mov ecx,esi ; call [eax+0x1FC]
}

} // namespace h2::impl
