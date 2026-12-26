// FUN_00580460 -- 0x00580460 -- reset the 50-entry call-method table of the Scene script interface at 0x006B5D98 and its counter: `rep stosd` of 0x32 zero dwords, then [0x006B5E60] = 0.
// Only caller: FUN_00580260 (0x00580266, with ECX = the singleton, which this function never reads).
//
//   uint32_t __thiscall FUN_00580460(<ECX never read>);     // plain RET, no stack argument; EAX = 0 (`xor eax,eax`, untouched afterwards: all of EAX)
//
//   for i in 0..0x31: [0x006B5D98 + 4*i] = 0;     // ascending; the table ends exactly at the counter (0x006B5D98 + 0xC8 = 0x006B5E60)
//   [0x006B5E60] = 0;
//   return 0;
//
// Globals: 0x006B5D98 (200 bytes written, address-of immediate), 0x006B5E60 (written). Verified in the function lab (tests/lab/FUN_00580460.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00580460(void* /*ecx*/, void* /*edx*/) {
    for (unsigned i = 0; i < 0x32u; ++i) h2::gset<uint32_t>(0x006B5D98u + 4u * i, 0u);
    h2::gset<uint32_t>(0x006B5E60, 0u);
    return 0u;
}

} // namespace h2::impl
