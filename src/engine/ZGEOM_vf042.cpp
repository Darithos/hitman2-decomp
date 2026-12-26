// ZGEOM vtable slot 42 -- 0x0043E5D0 -- forward four stack arguments to 0x005C2650 (an interpolation of two 6-float records) in registers and on the stack. `this` is not used.
//
//   uint32_t __thiscall ZGEOM_vf042(ZGEOM* this /*ignored*/, void* a1, void* a2, void* a3, uint32_t a4);       // RET 0x10; EAX = the callee's EAX (see below)
//
// return 0x005C2650(a1 in ECX, a2 in EDX, a3, a4);
//   The callee is a __fastcall-style function: ECX = a1 (output), EDX = a2 (source, copied with `mov esi,edx`), then two stack arguments (RET 8): a3 (pointer) and
//   a4 (the factor, a float passed as a raw dword: kept as uint32_t here so a signalling NaN is not altered). The original overwrites ECX and EDX before using
//   them: the `this` / EDX it is entered with play no part.
// The original is `void` in the decompile but its EAX is the callee's: it is returned (callers may read it).
//
// EAX AT THE CALL (partial-EAX review fix, 2026-10-11): 0x005C2650 does not always write EAX. Its early exits are `fld [esp+0x10] ; fcomp [..] ; fnstsw ax ; ... ; rep movsd ; ret 8`
// (and the same after a second compare at 0x005C2681): AX alone is written (the x87 status word), so EAX = (EAX AT ITS ENTRY & 0xFFFF0000) | FSW. The original's EAX at the call
// is a4: `mov eax,[esp+0x10]` is the first instruction and `push eax` does not change it. A plain C++ call returns whatever EAX the compiler held, so the call goes through a
// small naked thunk (ZGEOM_vf042_Call5C2650) that loads ECX = a1, EDX = a2, EAX = a4 and pushes a4, a3 exactly like the original. (The AX part is the live FPU status word of the
// callee's own compare; in the lab the callee is a mock that writes AX from its script.)
// Verified in the function lab (tests/lab/ZGEOM_vf042.cpp), full EAX compared; the 0x005C2650 mock is a naked EAX pass-through (sometimes no write, AL only, AX only, full).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

namespace {
// mov ecx,a1 ; mov edx,a2 ; mov eax,a4 ; push a4 ; push a3 ; call fn   -- the __fastcall-style callee (RET 8); this thunk pops its own 5 dwords.
__declspec(naked) uint32_t __stdcall ZGEOM_vf042_Call5C2650(uintptr_t fn, void* a1, void* a2, uint32_t a3, uint32_t a4) {
    __asm {
        push dword ptr [esp + 20]       // a4
        push dword ptr [esp + 20]       // a3   (each push moves ESP by 4, so the next lower argument sits at the same displacement)
        mov  ecx, [esp + 16]            // a1
        mov  edx, [esp + 20]            // a2
        mov  eax, [esp + 28]            // a4
        call dword ptr [esp + 12]       // fn
        ret  20
    }
}
} // namespace

uint32_t __fastcall ZGEOM_vf042(void* /*self*/, void* /*edx*/, void* a1, void* a2, void* a3, uint32_t a4) {
    return ZGEOM_vf042_Call5C2650(h2::resolveCall(0x005C2650), a1, a2, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a3)), a4);
}

} // namespace h2::impl
