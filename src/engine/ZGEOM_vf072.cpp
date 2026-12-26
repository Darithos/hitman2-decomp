// ZGEOM::vf072 -- 0x0043E420 -- two virtual calls on the object passed as the first argument (this is only forwarded).
//
//   uint32_t __thiscall ZGEOM_vf072(ZGEOM* this, void* target, uint32_t a, uint32_t b);              // RET 0xC; RETURNS the vf67 result (callers use it)
//
// target.vf87(a, b);  return target.vf67(0x20, b, a & 0xFFFF, this);       (the original leaves the second call's EAX in place; the first result is ignored)
// Verified in the function lab (tests/lab/ZGEOM_vf072.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf072(void* self, void* /*edx*/, void* target, uint32_t a, uint32_t b) {
    h2::vcall<void>(target, 87, a, b);
    return h2::vcall<uint32_t>(target, 67, 0x20u, b, a & 0xFFFFu, static_cast<const void*>(self));
}

} // namespace h2::impl
