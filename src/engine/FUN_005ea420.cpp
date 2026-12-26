// FUN_005ea420 -- 0x005EA420 -- serialised size of a counted array object: [this+0x10] + 4 * [this+8] - [this+0xC] + 9.
//
//   uint32_t __thiscall FUN_005ea420(void* this);                   // plain RET, no stack argument; EAX = the sum (`lea eax,[edx+eax*4]` ... `add eax,9`, all of EAX, wraps mod 2^32)
//
// Verified in the function lab (tests/lab/FUN_005ea420.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;

uint32_t __fastcall FUN_005ea420(void* self, void* /*edx*/) {
    const uint32_t edx = rd<uint32_t>(self, 0x10);
    uint32_t eax = rd<uint32_t>(self, 0x08);
    eax = edx + eax * 4u;
    eax -= rd<uint32_t>(self, 0x0C);
    return eax + 9u;
}

} // namespace h2::impl
