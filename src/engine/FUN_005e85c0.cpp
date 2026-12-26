// FUN_005e85c0 -- 0x005E85C0 -- SDL engine: release one reference: run the cleanup 0x005E8620(this, a) and, when the counter [this] reaches 0, call the (empty) 0x00404C80.
//
//   uint32_t __thiscall FUN_005e85c0(void* this, uint32_t a);      // RET 4; caller 0x005E7358 (FUN_005E72A0)
//
//   r = 0x005E8620(this, a) ;          // __thiscall RET 4 (159 bytes; its first instruction writes EAX, so the entry EAX plays no role)
//   if (--[this] == 0) 0x00404C80(this) ;    // `dec dword ptr [esi] ; jnz` : read-modify-write of [this] AFTER the call; 0x00404C80 is a lone `ret` (never writes EAX)
//   return r ;                         // EAX at the RET = 0x005E8620's EAX in full: the lone-`ret` callee leaves it alone, nothing else writes EAX
// The ignored result of 0x00404C80 is NOT returned (a plain call would hand back whatever the compiler had in EAX); the lab stands a naked EAX-preserving mock in for it.
// Verified in the function lab (tests/lab/FUN_005e85c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e85c0(void* self, void* /*edx*/, uint32_t a) {
    const uint32_t r = h2::callThis<uint32_t>(0x005E8620, self, a);
    const uint32_t n = h2::rd<uint32_t>(self, 0) - 1u;
    h2::wr<uint32_t>(self, 0, n);
    if (n == 0) h2::callThis<uint32_t>(0x00404C80, self);
    return r;
}

} // namespace h2::impl
