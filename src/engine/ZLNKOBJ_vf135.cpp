// ZLNKOBJ::vf135 -- 0x0047F050 -- forward to vf133 with the extra constants (0, -1.0f, 1.0f).
//
//   uint32_t __thiscall ZLNKOBJ_vf135(ZLNKOBJ* this, uint32_t a, uint32_t b);                         // RET 8; RETURNS what vf133 returns in EAX (callers use it); ST0 is left as vf133 leaves it
//
// return this.vf133(a, b, 0, -1.0f, 1.0f);
// Verified in the function lab (tests/lab/ZLNKOBJ_vf135.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf135(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    return h2::vcall<uint32_t>(self, 133, a, b, 0u, -1.0f, 1.0f);
}

} // namespace h2::impl
