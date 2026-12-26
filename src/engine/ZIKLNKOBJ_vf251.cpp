// ZIKLNKOBJ::vf251 -- 0x004715A0 -- vf161(0, a).
//
//   uint32_t __thiscall ZIKLNKOBJ_vf251(ZIKLNKOBJ* this, uint32_t a);                                 // RET 4; RETURNS vf161's EAX (left untouched by the original; callers use it)
//
// return this.vf161(0, a);
// Verified in the function lab (tests/lab/ZIKLNKOBJ_vf251.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZIKLNKOBJ_vf251(void* self, void* /*edx*/, uint32_t a) {
    return h2::vcall<uint32_t>(self, 161, 0u, a);
}

} // namespace h2::impl
