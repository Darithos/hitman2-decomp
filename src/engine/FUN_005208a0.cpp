// FUN_005208a0 -- 0x005208A0 -- ZHITMAN2: is control mode 1 anywhere on the 5-entry mode stack at this+0x11F0 ?
//
//   uint32_t __thiscall FUN_005208a0(void* this);                  // plain RET, no stack argument; EAX = 1 (found) or 0 (not found), all of EAX
//
//   for (i = 0; i < 5; ++i) if ([this + 0x11F0 + 4*i] == 1) return 1;
//   return 0;
//
// EAX: `xor eax,eax` is the loop counter; on a hit `mov al,1` (counter is 0..4, so EAX = 1 exactly); on the miss path the counter is 5 and `xor al,al` leaves 0. Full EAX, so uint32_t.
// Callers (OnFootContact, several sites) call it as a method, nothing pushed. No callee, no global.
// Verified in the function lab (tests/lab/FUN_005208a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005208a0(void* self, void* /*edx*/) {
    for (uint32_t i = 0; i < 5; ++i)
        if (h2::rd<uint32_t>(self, 0x11F0 + 4 * i) == 1u) return 1u;
    return 0u;
}

} // namespace h2::impl
