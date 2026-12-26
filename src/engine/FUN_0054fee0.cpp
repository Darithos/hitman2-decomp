// FUN_0054fee0 -- 0x0054FEE0 -- (renderbase.cpp) forward a request code to 0x0054C6C0, first calling 0x0054FF10 when the code is 0x105.
//
//   uint32_t __thiscall FUN_0054fee0(void* this, uint32_t code);     // RET 4; EAX = what 0x0054C6C0 leaves in EAX
//
//   if (code == 0x105) 0x0054FF10(this);        // __thiscall, RET 0 (read from the callee's asm), ECX = this unchanged
//   return 0x0054C6C0(this, code);              // __thiscall, RET 4
// EAX AT THE RET: the result of the last call, 0x0054C6C0, and the original never writes EAX before it: EAX at that call is the CALLER's EAX (entryEax) when code != 0x105, else the result of
// the 0x0054FF10 call, which itself is entered with the caller's EAX. Neither callee is known to write all of EAX on every path, so both calls go through naked preload thunks and the second
// parameter is `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX); the lab mocks are naked pass-throughs.
// Verified in the function lab (tests/lab/FUN_0054fee0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

namespace {
// mov ecx, ecxv ; mov eax, eaxIn ; push a1 ; call fn   -- an original __thiscall callee with ONE stack argument (RET 4).
__declspec(naked) uint32_t __stdcall FUN_0054fee0_CallThisEax1(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn, uint32_t a1) {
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
__declspec(naked) uint32_t __stdcall FUN_0054fee0_CallThisEax0(uintptr_t fn, uint32_t ecxv, uint32_t eaxIn) {
    __asm {
        mov  edx, [esp + 4]
        mov  ecx, [esp + 8]
        mov  eax, [esp + 12]
        call edx
        ret  12
    }
}
} // namespace

uint32_t __fastcall FUN_0054fee0(void* self, uint32_t entryEax, uint32_t code) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    uint32_t eax = entryEax;
    if (code == 0x105u) eax = FUN_0054fee0_CallThisEax0(h2::resolveCall(0x0054FF10), me, eax);
    return FUN_0054fee0_CallThisEax1(h2::resolveCall(0x0054C6C0), me, eax, code);
}

} // namespace h2::impl
