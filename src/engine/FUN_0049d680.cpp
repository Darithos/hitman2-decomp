// FUN_0049d680 -- 0x0049D680 -- store a 22.10 fixed-point style value into this+0x7E: 0 when a1 == 0, else ((a1 << 10) + [g_pSysInterface+0x38]) >> 10 (arithmetic shift). Returns 0.
// Vtable-only (data reference 0x0064CE80, no direct caller); ECX = this (read only in the stores).
//
//   uint32_t __thiscall FUN_0049d680(void* this, uint32_t a1);   // RET 4; EAX = 0 (`xor eax,eax` on both paths, all of EAX)
//
//   if (a1 == 0) { [this+0x7E] = 0; return 0; }                    // the global is not touched on this path
//   base = [[0x006A8C64] + 0x38];                                  // g_pSysInterface (a pointer global, read unchecked), dword at +0x38
//   [this+0x7E] = (int32_t)((a1 << 10) + base) >> 10;              // `shl eax,10 ; add eax,esi ; sar eax,10`, 32-bit wrap-around, SAR = arithmetic
//   return 0;
//
// Verified in the function lab (tests/lab/FUN_0049d680.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0049d680(void* self, void* /*edx*/, uint32_t a1) {
    if (a1 == 0u) {
        h2::wr<uint32_t>(self, 0x7E, 0u);
        return 0u;
    }
    const void* sys = h2::gp(0x006A8C64);
    const uint32_t base = h2::rd<uint32_t>(sys, 0x38);
    const int32_t r = static_cast<int32_t>((a1 << 10) + base) >> 10;
    h2::wr<int32_t>(self, 0x7E, r);
    return 0u;
}

} // namespace h2::impl
