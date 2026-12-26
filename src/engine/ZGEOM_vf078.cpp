// ZGEOM::vf078 -- 0x0043DDC0 -- resolve through vf58 and, if that yields something, pass it to vf79.
//
//   uint32_t __thiscall ZGEOM_vf078(ZGEOM* this, uint32_t a);                                        // RET 4; RETURNS the last callee's EAX (callers use it)
//
// r = this.vf58(a);  if (r) return this.vf79(r);  return r (== 0);
// EAX at the RET: the vf79 result when r != 0, else the vf58 result, which is 0.
// Verified in the function lab (tests/lab/ZGEOM_vf078.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf078(void* self, void* /*edx*/, uint32_t a) {
    const uint32_t r = h2::vcall<uint32_t>(self, 58, a);
    if (r != 0) return h2::vcall<uint32_t>(self, 79, r);
    return r;
}

} // namespace h2::impl
