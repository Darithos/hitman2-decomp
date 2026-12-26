// FUN_005eaea0 -- 0x005EAEA0 -- SDL engine vtable slot (data reference 0x006615A4): is the kernel object handle [0x006CD068] signalled right now? (WaitForSingleObject(h, 0) == 0)
//
//   uint32_t __thiscall FUN_005eaea0(void* this);        // plain RET, no stack argument, ECX unused; vtable data reference only (no direct caller)
//
//   h = [0x006CD068] ;                                   // global read (a HANDLE, 0 until set), read BEFORE the IAT slot
//   r = WaitForSingleObject(h, 0) ;                      // `push 0 ; push eax ; call [0x0063B074]` (KERNEL32 IAT slot, __stdcall, pops 2 arguments)
//   neg eax ; sbb al,al ; inc al ; ret                   // AL = (r == 0) ? 1 : 0, bits 8..31 = those of -r
// EAX AT THE RET = ((0 - r) & 0xFFFFFF00) | (r == 0 ? 1 : 0): only AL is rewritten by `sbb al,al ; inc al` on top of the NEG result. (`neg` sets CF when r != 0: sbb gives 0xFF, inc gives 0.)
// Global read: 0x006CD068. The IAT slot is read at the call, like the original (`call [mem]`); the lab points it at a mock (the real API never runs).
// Verified in the function lab (tests/lab/FUN_005eaea0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005eaea0(void* /*self*/, void* /*edx*/) {
    typedef uint32_t(__stdcall * Api)(uint32_t, uint32_t);
    const uint32_t h = h2::g<uint32_t>(0x006CD068);
    const uint32_t r = reinterpret_cast<Api>(static_cast<uintptr_t>(h2::g<uint32_t>(0x0063B074)))(h, 0u);
    return ((0u - r) & 0xFFFFFF00u) | (r == 0u ? 1u : 0u);
}

} // namespace h2::impl
