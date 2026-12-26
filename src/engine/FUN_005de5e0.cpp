// FUN_005de5e0 -- 0x005DE5E0 -- reserve n bytes for a fixed-capacity buffer object: allocate, set begin/end/limit/capacity, clear the flag byte.
//
//   uint32_t __thiscall FUN_005de5e0(void* this, uint32_t n);        // RET 4; EAX = base + n - 1 (the last `lea eax,[eax+edi-1]`, all of EAX)
//
//   base = 0x005D4FD0(n);                  // allocator: __cdecl (`add esp,4` by the caller), one argument, writes all of EAX
//   [this+4] = base;  [this+8] = base;  [this+0x10] = n;  [this+0xC] = base + n - 1;  byte [this+0x14] = 0;
//   return base + n - 1;
//
// Callers: 0x0046F38F (Load), 0x005E98B8 / 0x005DC77C (computed calls), data ref 0x00648124 (vtable).
// Verified in the function lab (tests/lab/FUN_005de5e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005de5e0(void* self, void* /*edx*/, uint32_t n) {
    const uint32_t base = h2::callCdecl<uint32_t>(0x005D4FD0, n);
    h2::wr<uint32_t>(self, 4, base);
    h2::wr<uint32_t>(self, 8, base);
    const uint32_t last = base + n - 1u;
    h2::wr<uint32_t>(self, 0x10, n);
    h2::wr<uint32_t>(self, 0xC, last);
    h2::wr<uint8_t>(self, 0x14, 0);
    return last;
}

} // namespace h2::impl
