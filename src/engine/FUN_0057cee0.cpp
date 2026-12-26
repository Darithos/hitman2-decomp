// FUN_0057cee0 -- 0x0057CEE0 -- reset the 50-entry method table at 0x006B5BB0 and its counter 0x006B5C78: `rep stosd` of 0x32 zero dwords, then [0x006B5C78] = 0.
//
//   uint32_t __cdecl FUN_0057cee0();      // plain RET, no argument, ECX is written before use (a free function); EAX = 0 (`xor eax,eax`, untouched afterwards: all of EAX)
//
//   for i in 0..0x31: [0x006B5BB0 + 4*i] = 0;     // ascending; the table ends exactly at the counter (0x006B5BB0 + 0xC8 = 0x006B5C78)
//   [0x006B5C78] = 0;
//   return 0;
//
// Caller (direct): 0x0057CCE0 (FUN_0057cce0, the first instruction), which reloads ECX afterwards; EAX = 0 is the result of FUN_0057cce0 when its global is null (callers see it). EDI is restored, ECX is 0 after the `rep`. Same code in the twin interface classes.
// Globals: 0x006B5BB0 (200 bytes written, address-of immediate), 0x006B5C78 (written).
// Verified in the function lab (tests/lab/FUN_0057cee0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_0057cee0() {
    for (unsigned i = 0; i < 0x32u; ++i) h2::gset<uint32_t>(0x006B5BB0u + 4u * i, 0u);
    h2::gset<uint32_t>(0x006B5C78, 0u);
    return 0u;
}

} // namespace h2::impl
