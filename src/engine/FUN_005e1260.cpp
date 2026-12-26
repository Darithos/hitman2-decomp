// FUN_005e1260 -- 0x005E1260 -- (opaquetype_string) pass (a1, a2) to the base 0x005DE790, tell a1 the element count, then run 0x005EAC60 on every 8-byte element.
//
//   uint32_t __thiscall FUN_005e1260(void* this, void* a1, uint32_t a2);   // RET 8, ECX = this
//   0x005DE790(this, a1, a2);                          // __thiscall, RET 8, result dead
//   vcall(a1, slot 0x2C/4 = 11, [this+0x14]);          // call [[a1]+0x2c], ECX = a1, one stack arg (RET 4 assumed: slot of the unknown receiver class), result dead
//   for (i = 0; i < [this+0x14]; ++i)                  // count re-read every round (unsigned compare)
//       0x005EAC60(ECX = [this+0xc] + i*8 (re-read), a1, a2, 0);   // __thiscall, RET 12
//   return [this+0x14];                                // EAX = the last re-read of the count (0 when the count was 0)
//
// pad 0x005E1289 (7 bytes, `lea esp,[esp]`, executed once on the way into the loop; not reproduced by the C++ loop)
// Verified in the function lab (tests/lab/FUN_005e1260.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005e1260(void* self, void* /*edx*/, void* a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x005DE790, self, (uint32_t)(uintptr_t)a1, a2);
    h2::vcall<uint32_t>(a1, 0x2c / 4, h2::rd<uint32_t>(self, 0x14));
    uint32_t cnt = h2::rd<uint32_t>(self, 0x14);
    for (uint32_t i = 0; cnt != 0 && i < cnt;) {
        const uint32_t base = h2::rd<uint32_t>(self, 0xc);
        h2::callThis<uint32_t>(0x005EAC60, (void*)(uintptr_t)(base + i * 8u), (uint32_t)(uintptr_t)a1, a2, 0u);
        cnt = h2::rd<uint32_t>(self, 0x14);
        ++i;
    }
    return cnt;
}

} // namespace h2::impl
