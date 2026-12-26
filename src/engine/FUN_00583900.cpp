// FUN_00583900 -- 0x00583900 -- reset the 50-entry call-method table of a script interface at 0x006B5E68 and its counter (twin of FUN_00580460): `rep stosd` of 0x32 zero dwords, then
// [0x006B5F30] = 0. Only caller: FUN_00583700 (0x00583706, with ECX = the singleton, which this function never reads).
//
//   uint32_t __thiscall FUN_00583900(<ECX never read>);     // plain RET, no stack argument; EAX = 0 (`xor eax,eax`, untouched afterwards: all of EAX)
//
//   for i in 0..0x31: [0x006B5E68 + 4*i] = 0;     // ascending; the table ends exactly at the counter (0x006B5E68 + 0xC8 = 0x006B5F30)
//   [0x006B5F30] = 0;
//   return 0;
//
// Globals: 0x006B5E68 (200 bytes written, address-of immediate), 0x006B5F30 (written). Verified in the function lab (tests/lab/FUN_00583900.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00583900(void* /*ecx*/, void* /*edx*/) {
    for (unsigned i = 0; i < 0x32u; ++i) h2::gset<uint32_t>(0x006B5E68u + 4u * i, 0u);
    h2::gset<uint32_t>(0x006B5F30, 0u);
    return 0u;
}

} // namespace h2::impl
