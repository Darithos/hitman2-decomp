// FUN_005e1470 -- 0x005E1470 -- reset the 50-entry registration table at 0x006C6F78 and its counter: `rep stosd` of 0x32 zero dwords, then [0x006C7040] = 0.
//
//   uint32_t __cdecl FUN_005e1470();      // plain RET, no argument, ECX is written before use (a free function); EAX = 0 (`xor eax,eax`, untouched afterwards: all of EAX)
//
//   for i in 0..0x31: [0x006C6F78 + 4*i] = 0;     // ascending; the table ends exactly at the counter (0x006C6F78 + 0xC8 = 0x006C7040)
//   [0x006C7040] = 0;
//   return 0;
//
// Callers (direct): 0x005D47BB (FUN_005d4720), 0x005D4D85 (FUN_005d4d80). The twin table 0x006C6EA8 / counter 0x006C6F70 belongs to FUN_005e0700 / FUN_005e0920.
// Globals: 0x006C6F78 (200 bytes written, address-of immediate), 0x006C7040 (written).
// Verified in the function lab (tests/lab/FUN_005e1470.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_005e1470() {
    for (unsigned i = 0; i < 0x32u; ++i) h2::gset<uint32_t>(0x006C6F78u + 4u * i, 0u);
    h2::gset<uint32_t>(0x006C7040, 0u);
    return 0u;
}

} // namespace h2::impl
