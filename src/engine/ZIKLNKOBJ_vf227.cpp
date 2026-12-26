// ZIKLNKOBJ::vf227 -- 0x004704D0 -- vf164(0x16).
//
//   uint32_t __thiscall ZIKLNKOBJ_vf227(ZIKLNKOBJ* this);                                                      // RET; RETURNS the result of the vf164 call (EAX passes straight through; callers use it)
//
// this.vf164(0x16);
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf227.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf227(void* self, void* /*edx*/) {
    return h2::vcall<uint32_t>(self, 164, 0x16u);
}

} // namespace h2::impl
