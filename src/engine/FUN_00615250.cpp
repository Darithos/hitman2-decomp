// FUN_00615250 -- 0x00615250 -- (ragdoll2.cpp) run two member functions of this in turn (0x00615150 with the argument, then 0x006167E0), then clear the dword at this+0x2E.
//
//   uint32_t __thiscall FUN_00615250(void* this, uint32_t arg);     // RET 4; EAX = what 0x006167E0 leaves in EAX
//
//   0x00615150(this, arg)     // __thiscall, RET 4 (read from the callee's asm), EAX at the call = arg (`mov eax,[esp+4]`)
//   0x006167E0(this)          // __thiscall, RET 0, EAX at the call = whatever 0x00615150 left in EAX
//   [this+0x2E] = 0 ;         // after both calls (written last: the callees may write that dword themselves)
//   return EAX of the 0x006167E0 call ;
// EAX AT THE RET: the result of the LAST call, 0x006167E0. Neither callee is known to write all of EAX on every path, so BOTH calls go through naked preload thunks that enter the callee with the
// original's EAX (arg for the first, the first call's result for the second); the lab mocks are naked pass-throughs that sometimes return their entry EAX.
// Verified in the function lab (tests/lab/FUN_00615250.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- an original __thiscall callee with ONE stack argument (RET 4).
__declspec(naked) uint32_t __stdcall FUN_00615250_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
    __asm {
        push dword ptr [esp + 16]       // a1
        mov  edx, [esp + 8]             // fn
        mov  ecx, [esp + 12]            // ecxv
        mov  eax, [esp + 16]            // eaxIn
        call edx
        ret  16
    }
}
// same without a stack argument (RET 0).
__declspec(naked) uint32_t __stdcall FUN_00615250_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_00615250(void* self, void* /*edx*/, uint32_t arg) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    const uint32_t r1 = FUN_00615250_CallThisEax1(h2::resolveCall(0x00615150), me, arg, arg);
    const uint32_t r2 = FUN_00615250_CallThisEax0(h2::resolveCall(0x006167E0), me, r1);
    h2::wr<uint32_t>(self, 0x2E, 0u);
    return r2;
}

} // namespace h2::impl
