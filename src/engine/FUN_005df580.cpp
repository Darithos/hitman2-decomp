// FUN_005df580 -- 0x005DF580 -- reset the 50-entry registration table at 0x006C6EA8 and its counter: `rep stosd` of 0x32 zero dwords, then [0x006C6F70] = 0.
//
//   uint32_t __cdecl FUN_005df580();      // plain RET, no argument, ECX is written before use (a free function); EAX = 0 (`xor eax,eax`, untouched afterwards: all of EAX)
//
//   for i in 0..0x31: [0x006C6EA8 + 4*i] = 0;     // ascending; the table ends exactly at the counter (0x006C6EA8 + 0xC8 = 0x006C6F70)
//   [0x006C6F70] = 0;
//   return 0;
//
// The twin of FUN_005e1470 (table 0x006C6F78 / counter 0x006C7040). Globals: 0x006C6EA8 (200 bytes written, address-of immediate), 0x006C6F70 (written).
// Verified in the function lab (tests/lab/FUN_005df580.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_005df580() {
    for (unsigned i = 0; i < 0x32u; ++i) h2::gset<uint32_t>(0x006C6EA8u + 4u * i, 0u);
    h2::gset<uint32_t>(0x006C6F70, 0u);
    return 0u;
}

} // namespace h2::impl
