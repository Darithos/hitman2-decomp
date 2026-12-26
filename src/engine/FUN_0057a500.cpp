// FUN_0057a500 -- 0x0057A500 -- scriptfactory.cpp: reset the 50-entry method table at 0x006B5AD8 and its counter: `rep stosd` of 0x32 zero dwords, then [0x006B5BA0] = 0.
//
//   uint32_t __cdecl FUN_0057a500();      // plain RET, no argument; ECX is written before use (a free function: callers 0x0057A2E6 and 0x0057A31A load ECX with an unrelated value first
//                                         //   and re-load it after the call); EAX = 0 (`xor eax,eax`, untouched afterwards: all of EAX)
//
//   for i in 0..0x31: [0x006B5AD8 + 4*i] = 0;     // ascending; the table ends exactly at the counter (0x006B5AD8 + 0xC8 = 0x006B5BA0)
//   [0x006B5BA0] = 0;
//   return 0;
//
// Globals: 0x006B5AD8 (200 bytes written, address-of immediate), 0x006B5BA0 (written). EDI is saved and restored by the original.
// Verified in the function lab (tests/lab/FUN_0057a500.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_0057a500() {
    for (unsigned i = 0; i < 0x32u; ++i) h2::gset<uint32_t>(0x006B5AD8u + 4u * i, 0u);
    h2::gset<uint32_t>(0x006B5BA0, 0u);
    return 0u;
}

} // namespace h2::impl
