// FUN_00409130 -- 0x00409130 -- sum of the count fields (+0xC of each 16-byte entry from 0x006820C0) of the action table, which ends at the first entry whose key (+8) is 0.
//
//   uint32_t __thiscall FUN_00409130(void);                         // plain RET, no stack argument, ECX not read (caller: `mov ecx,esi ; call` but the callee overwrites ECX first)
//
//   if ([0x006820C8] == 0) return 0;
//   sum = 0; k = 0x006820C8; do { sum += [k + 4]; k += 0x10; } while ([k] != 0); return sum;        // EAX = the sum
// Globals read: keys 0x006820C8 + 16*i and counts 0x006820CC + 16*i.
// Verified in the function lab (tests/lab/FUN_00409130.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00409130(void* /*ecx*/, void* /*edx*/) {
    if (h2::g<uint32_t>(0x006820C8) == 0u) return 0u;
    uint32_t sum = 0;
    uint32_t k = 0x006820C8;
    do {
        const uint32_t cnt = h2::g<uint32_t>(k + 4);
        k += 0x10;
        sum += cnt;
    } while (h2::g<uint32_t>(k) != 0u);
    return sum;
}

} // namespace h2::impl
