// FUN_005e6800 -- 0x005E6800 -- scriptvm.cpp: remember the previous value pair, resolve a new value through 0x005E7880 and mark the object dirty.
//
//   uint32_t __thiscall FUN_005e6800(void* this, uint32_t a1, uint32_t a2);       // RET 8; EAX = the result of 0x005E7880(a1) (nothing writes EAX afterwards)
//
//   c = [this+0x94] ;  d = [this+0x98] ;  [this+0x12] = a2 ;  [this+0x9C] = c ;  [this+0xA0] = d ;
//   r = 0x005E7880(this, a1) ;                            // thiscall, one stack argument (RET 4); it writes EAX on every path (a computed offset, or the handler's result with EAX = handler)
//   [this+0x94] = r ;  [this+0xA] = 0xFFFFFFFF ;  byte[this+0x9B] |= 0x80 ;  return r ;
//
// Verified in the function lab (tests/lab/FUN_005e6800.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall FUN_005e6800(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t c = rd<uint32_t>(self, 0x94);
    const uint32_t d = rd<uint32_t>(self, 0x98);
    wr<uint32_t>(self, 0x12, a2);
    wr<uint32_t>(self, 0x9C, c);
    wr<uint32_t>(self, 0xA0, d);
    const uint32_t r = h2::callThis<uint32_t>(0x005E7880, self, a1);
    wr<uint32_t>(self, 0x94, r);
    wr<uint32_t>(self, 0xA, 0xFFFFFFFFu);
    wr<uint8_t>(self, 0x9B, static_cast<uint8_t>(rd<uint8_t>(self, 0x9B) | 0x80u));
    return r;
}

} // namespace h2::impl
