// FUN_005e6850 -- 0x005E6850 -- (scriptvm) reset block: copy [+0x9c]/[+0xa0] to [+0x94]/[+0x98], set the vtable at [+0x12]; when the dword at [+0xa] is not -1 re-init through 0x005E6620.
//
//   uint32_t __thiscall FUN_005e6850(void* this);   // plain RET, no stack args, ECX = this
//   [+0x94] = [+0x9c]; [+0x98] = [+0xa0]; [+0x12] = 0x0069C838;     // unaligned dword accesses at +0x12, +0xa, +0x6, +0xe
//   if ([+0xa] != -1) { 0x005E6620(this, [+0xa]);                  // __thiscall RET 4, result dead (EAX overwritten by xor)
//                       word [+0x9a] = (word[+0x9a] & 0xFFF1) | 1; [+0x6] = 0; [+0xe] = 0; return 0; }
//   return [+0xa];                                                 // == 0xFFFFFFFF
//
// Verified in the function lab (tests/lab/FUN_005e6850.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e6850(void* self, void* /*edx*/) {
    const uint32_t eax = h2::rd<uint32_t>(self, 0x9c);
    const uint32_t ecx = h2::rd<uint32_t>(self, 0xa0);
    h2::wr<uint32_t>(self, 0x94, eax);
    const uint32_t k = h2::rd<uint32_t>(self, 0xa);
    h2::wr<uint32_t>(self, 0x98, ecx);
    h2::wr<uint32_t>(self, 0x12, 0x0069C838u);
    if (k == 0xFFFFFFFFu) return k;
    h2::callThis<uint32_t>(0x005E6620, self, k);
    const uint32_t edx = ((uint32_t)h2::rd<uint16_t>(self, 0x9a) & 0xFFF1u) | 1u;
    h2::wr<uint16_t>(self, 0x9a, (uint16_t)edx);
    h2::wr<uint32_t>(self, 0x6, 0u);
    h2::wr<uint32_t>(self, 0xe, 0u);
    return 0u;
}

} // namespace h2::impl
