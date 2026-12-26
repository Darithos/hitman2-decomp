// FUN_0040e9f0 -- 0x0040E9F0 -- vtable method (slot 45 of the classes with vtables 0x0063B920 / 0x0063BA40): look a name up through vf70 and ask vf26 whether the result is valid.
//
//   uint32_t __thiscall FUN_0040e9f0(void* this, uint32_t a1);   // RET 4; EAX = (r2 & 0xFFFFFF00) | (r2 != 0), r2 = the result of the vf26 call (`setnz al` writes only AL)
//
//   r1 = this.vf70(a1);                 // call [vt+0x118], one stack argument (0x0040D900, RET 4), ECX = this
//   r2 = this.vf26(r1);                 // call [vt+0x68],  one stack argument (0x0040E980, RET 4), ECX = this; the vtable is re-read between the two calls
//   return (r2 & 0xFFFFFF00) | (r2 != 0);
//
// Callee-EAX (R1): `setnz al` leaves EAX bits 8..31 as they were after the vf26 call, and a virtual callee may return without writing EAX. EAX at the vf26 call is r1 (the vf70 result,
// still in EAX after the `push eax`), and EAX at the vf70 call is the vtable pointer (`mov eax,[esi]`): the original's vf70 target (0x0040D900, `jz`/early paths) and the vf26 targets
// (0x0040E980) were read but derived classes could override them, so BOTH calls go through naked thunks that load ECX/EAX/EDX like the original (the lab mocks sometimes return
// without writing EAX or write only AL).
// Verified in the function lab (tests/lab/FUN_0040e9f0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

namespace {
// mov ecx,[esp+8](a1) ; mov eax,[esi] ; push ecx ; mov ecx,esi ; call [eax+0x118]   (EAX = the vtable pointer at the call)
__declspec(naked) uint32_t __stdcall F9F0_Call70(void* /*obj*/, uint32_t /*a1*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [ecx]
        push dword ptr [esp + 8]
        call dword ptr [eax + 0x118]
        ret  8
    }
}
// mov edx,[esi] ; push eax ; mov ecx,esi ; call [edx+0x68]   (EAX = the vf70 result at the call)
__declspec(naked) uint32_t __stdcall F9F0_Call26(void* /*obj*/, uint32_t /*eaxIn*/) {
    __asm {
        mov  ecx, [esp + 4]
        mov  eax, [esp + 8]
        mov  edx, [ecx]
        push eax
        call dword ptr [edx + 0x68]
        ret  8
    }
}
} // namespace

uint32_t __fastcall FUN_0040e9f0(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t r1 = F9F0_Call70(self, a1);
    const uint32_t r2 = F9F0_Call26(self, r1);
    return (r2 & 0xFFFFFF00u) | (r2 != 0u ? 1u : 0u);
}

} // namespace h2::impl
