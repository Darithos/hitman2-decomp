// ZHITMAN2::vf395 -- 0x0051F380 -- run vf341() and vf338(1), report success.
//
//   uint32_t __thiscall ZHITMAN2_vf395(ZHITMAN2* this, uint32_t, uint32_t, uint32_t, uint32_t);        // RET 0x10 (four stack arguments, none read); AL = 1, bits 8..31 = see below
//
// r1 = this.vf341();  r2 = this.vf338(1);  return (r2 & 0xFFFFFF00) | 1;                              // `mov al,1` after the last call
//
// EAX AT THE RET AND AT THE CALLS (it was `bool` until 2026-10-11): nothing in the original writes EAX except the two calls and the final `mov al,1`.
//   * vf341 (`call [eax+0x554]`) is entered with EAX = the vtable pointer (`mov eax,[esi]`). ZHITMAN2's slot 341 is 0x0045C170, which never writes EAX (a bare `ret` after a `dec`/`mov byte`), so its
//     result is that vtable pointer.
//   * vf338(1) (`call [edx+0x548]`) is entered with EAX = the vf341 result. ZHITMAN2's slot 338 is 0x0051EEB0, which overwrites EAX in its first instructions (`mov eax,[esp+8]`) and ends in
//     `mov al,1` / `xor al,al`, so there the entry EAX does not reach the result -- it is preloaded anyway, to be exact whatever the slot holds.
// A C++ call cannot choose EAX, so both calls go through small naked thunks (ZHITMAN2_vf395_CallVf341 / _CallVf338) that load ECX, EAX and the stack argument like the original; the final
// `mov al,1` is applied to the result of the second call.
// Verified in the function lab (tests/lab/ZHITMAN2_vf395.cpp), full EAX compared; both slot mocks are naked pass-throughs that log the EAX they are entered with and sometimes return without
// writing EAX / write only AL / write all of it. Not hooked into the game.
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
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf395_CallVf341(void* self) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        call dword ptr [eax + 0x554]
        ret  4
    }
}
// mov edx, [self] ; push a1 ; mov ecx, self ; mov eax, eaxIn ; call [edx + 0x548]   (vtable slot 338, one stack argument that the callee pops)
__declspec(naked) uint32_t __stdcall ZHITMAN2_vf395_CallVf338(void* self, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 12]       // a1
        mov  ecx, [esp + 8]             // self
        mov  eax, [esp + 12]            // eaxIn
        mov  edx, [ecx]
        call dword ptr [edx + 0x548]
        ret  12
    }
}
} // namespace

uint32_t __fastcall ZHITMAN2_vf395(void* self, void* /*edx*/, uint32_t, uint32_t, uint32_t, uint32_t) {
    const uint32_t r1 = ZHITMAN2_vf395_CallVf341(self);                                               // EAX at the call = the vtable pointer
    const uint32_t r2 = ZHITMAN2_vf395_CallVf338(self, r1, 1u);                                       // EAX at the call = the vf341 result
    return (r2 & 0xFFFFFF00u) | 1u;                                                                   // mov al,1
}

} // namespace h2::impl
