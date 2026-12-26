// ZIKLNKOBJ::vf226 -- 0x004704C0 -- vf164(0x17).
//
//   uint32_t __thiscall ZIKLNKOBJ_vf226(ZIKLNKOBJ* this);                                                      // RET; returns the EAX of the vf164 call (callers use it)
//
// return this.vf164(0x17);
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf226.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf226(void* self, void* /*edx*/) {
    return h2::vcall<uint32_t>(self, 164, 0x17u);
}

} // namespace h2::impl
