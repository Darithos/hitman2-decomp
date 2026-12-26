// FUN_00574770 -- 0x00574770 -- copy constructor / assignment of a 12-byte value (tracklnk_hm2_if.cpp): copy three dwords from *src to *this, return this.
//
//   void* __thiscall FUN_00574770(void* this, const void* src);   // RET 4; EAX = this (`mov eax,ecx` first, never rewritten)
//
//   this[0] = src[0]; this[1] = src[1]; this[2] = src[2];        // load / store pairs in this order (overlapping src and this behave as in the original)
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00574770.cpp, including overlapping src/this). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_00574770(void* self, void* /*edx*/, const void* src) {
    h2::wr<uint32_t>(self, 0, h2::rd<uint32_t>(src, 0));
    h2::wr<uint32_t>(self, 4, h2::rd<uint32_t>(src, 4));
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(src, 8));
    return self;
}

} // namespace h2::impl
