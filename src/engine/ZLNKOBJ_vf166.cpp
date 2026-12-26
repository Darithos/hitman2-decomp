// ZLNKOBJ::vf166 -- 0x0047D110 -- address of element `index` (0x30-byte stride, starting 0x1C into the block returned by vf170); null for a negative index.
//
//   uint32_t __thiscall ZLNKOBJ_vf166(ZLNKOBJ* this, int32_t index);                                  // RET 4; an address (32-bit arithmetic) or 0
//
// if (index < 0) return 0;  return this.vf170() + index * 0x30 + 0x1C;
// Verified in the function lab (tests/lab/ZLNKOBJ_vf166.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf166(void* self, void* /*edx*/, int32_t index) {
    if (index < 0) return 0;
    const uint32_t base = h2::vcall<uint32_t>(self, 170);
    return base + static_cast<uint32_t>(index) * 0x30u + 0x1Cu;
}

} // namespace h2::impl
