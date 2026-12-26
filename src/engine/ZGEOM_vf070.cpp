// ZGEOM::vf070 -- 0x0043E4A0 -- two virtual calls on this object, the second one passing an extra caller value.
//
//   uint32_t __thiscall ZGEOM_vf070(ZGEOM* this, uint32_t a, uint32_t b, uint32_t c);                // RET 0xC; RETURNS the vf67 result (callers use it)
//
// this.vf87(a, b);  return this.vf67(0x20, b, a & 0xFFFF, c);       (the original leaves the second call's EAX in place; the first result is ignored)
// Verified in the function lab (tests/lab/ZGEOM_vf070.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf070(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    h2::vcall<void>(self, 87, a, b);
    return h2::vcall<uint32_t>(self, 67, 0x20u, b, a & 0xFFFFu, c);
}

} // namespace h2::impl
