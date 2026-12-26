// FUN_00461850 -- 0x00461850 -- predicate: this+0x24 is set and (this+0x2C + 0x7800) is greater (signed) than g_pSysInterface[+0x38] (a time stamp).
// Callers: ClassFrameUpdate 0x00461597 (`mov ecx,esi ; call ; mov al,[esi+0xEC]`), FUN_00461990 0x004619AF (`test al,al`): only AL is used, but the whole EAX is reproduced.
//
//   uint32_t __thiscall FUN_00461850(void* this);          // plain RET, no stack argument
//
//   if ([this+0x24] == 0) return 0;                        // `xor al,al` on EAX = [this+0x24] = 0
//   s = [this+0x2C] + 0x7800;  return (s & 0xFFFFFF00) | ((int32_t)s > (int32_t)[ [0x006A8C64] + 0x38 ] ? 1 : 0);
//
// EAX at the ret: AL is the only byte written after EAX held the sum `s` (`mov al,1` / `xor al,al`): EAX bits 8..31 are those of s (`jle` = signed compare). It never keeps the
// caller's EAX (EAX is loaded first on every path), so no entryEax. The global g_pSysInterface is read after [this+0x2C] and dereferenced unchecked.
// Verified in the function lab (tests/lab/FUN_00461850.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00461850(void* self, void* /*edx*/) {
    if (h2::rd<uint32_t>(self, 0x24) == 0u) return 0u;
    const uint32_t a = h2::rd<uint32_t>(self, 0x2C);
    void* const sys = h2::gp(0x006A8C64);
    const int32_t limit = h2::rd<int32_t>(sys, 0x38);
    const uint32_t s = a + 0x7800u;
    return (s & 0xFFFFFF00u) | (static_cast<int32_t>(s) > limit ? 1u : 0u);
}

} // namespace h2::impl
