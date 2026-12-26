// ZHITMAN2::vf391 -- 0x0051F670 -- run vf341(), report success.
//
//   uint32_t __thiscall ZHITMAN2_vf391(ZHITMAN2* this, uint32_t, uint32_t, uint32_t, uint32_t);        // RET 0x10 (four stack arguments, none read); AL = 1, bits 8..31 = see below
//
// this.vf341();  return (EAX after the call & 0xFFFFFF00) | 1;                                         // `mov al,1` after the call
//
// EAX AT THE RET (it was `bool` until 2026-10-11): the original loads EAX = the vtable pointer (`mov eax,[ecx]`) and calls `[eax+0x554]` (vtable slot 341) with nothing written to EAX in
// between; then `mov al,1; ret 0x10`. ZHITMAN2's slot 341 is 0x0045C170 (`dec [ecx+0xB22]; jnz ret; mov [ecx+0xB0F],1; ret`), which NEVER writes EAX, so the result is
// (vtable pointer & 0xFFFFFF00) | 1 (and a method that did write EAX would leave its own value in bits 8..31). A C++ call cannot choose EAX, so the call goes through a small naked thunk
// (ZHITMAN2_vf391_CallVf341) that reads the vtable pointer into EAX and calls the slot exactly like the original; the `mov al,1` is then applied to its result.
// Verified in the function lab (tests/lab/ZHITMAN2_vf391.cpp), full EAX compared; the slot-341 mock is a naked pass-through that logs the EAX it is entered with and sometimes returns
// without writing EAX / writes only AL / writes all of it. Not hooked into the game.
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
// mov ecx, self ; mov eax, [ecx] ; call [eax + 0x554]   (vtable slot 341, no stack arguments; returns whatever EAX the callee leaves)
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf391_CallVf341(void* self) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x554]
        ret  4
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_vf391(void* self, void* /*edx*/, uint32_t, uint32_t, uint32_t, uint32_t) {
    const uint32_t r = ZHITMAN2_vf391_CallVf341(self);
    return (r & 0xFFFFFF00u) | 1u;                                                                    // mov al,1
}

} // namespace h2::impl
