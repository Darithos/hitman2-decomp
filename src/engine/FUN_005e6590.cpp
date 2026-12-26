// FUN_005e6590 -- 0x005E6590 -- (glacierhost) look up a value through the member at +0x84, store the result in [this+0x94].
//
//   uint32_t __thiscall FUN_005e6590(void* this, uint32_t a1);   // RET 4; caller unknown (no direct caller checked), ECX = this is read first
//   r = 0x005E9160(this->[0x84] as ECX, a1, dword at [this+0x12] (unaligned));   // __thiscall, RET 8
//   if (r == -1) { [this+0x94] += 8; return [this+0x94]; }
//   v = 0x005E7880(this, r);                                                    // __thiscall, RET 4; writes EAX on every path that returns
//   [this+0x94] = v; return v;
//
// EAX = the value stored in [this+0x94] (both paths). Verified in the function lab (tests/lab/FUN_005e6590.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e6590(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t r = h2::callThis<uint32_t>(0x005E9160, h2::rdp(self, 0x84), a1, h2::rd<uint32_t>(self, 0x12));
    if (r == 0xFFFFFFFFu) {
        const uint32_t v = h2::rd<uint32_t>(self, 0x94) + 8u;
        h2::wr<uint32_t>(self, 0x94, v);
        return v;
    }
    const uint32_t v = h2::callThis<uint32_t>(0x005E7880, self, r);
    h2::wr<uint32_t>(self, 0x94, v);
    return v;
}

} // namespace h2::impl
