// ZLNKOBJ::vf136 -- 0x0047F080 -- if vf138(a, 0) is false, return vf134(a, b); otherwise return 0.
//
//   uint32_t __thiscall ZLNKOBJ_vf136(ZLNKOBJ* this, uint32_t a, uint32_t b);                         // RET 8; only AL of the vf138 result is tested
//
// if (this.vf138(a, 0) & 0xFF) return 0;  return this.vf134(a, b);              // the vf134 result (EAX, and ST0) is passed through unchanged
// Verified in the function lab (tests/lab/ZLNKOBJ_vf136.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf136(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    if (h2::vcall<bool>(self, 138, a, 0u)) return 0;
    return h2::vcall<uint32_t>(self, 134, a, b);
}

} // namespace h2::impl
