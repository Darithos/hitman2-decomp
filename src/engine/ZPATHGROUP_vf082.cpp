// ZPATHGROUP::vf082 -- 0x004C3D90 -- vf48(1).
//
//   uint32_t __thiscall ZPATHGROUP_vf082(ZPATHGROUP* this);                                           // RET; RETURNS the vf48 result (tail call, callers use it)
//
// return this.vf48(1);
// The original's last instruction before RET is the vf48 call, so its EAX passes straight through.
// Verified in the function lab (tests/lab/ZPATHGROUP_vf082.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPATHGROUP_vf082(void* self, void* /*edx*/) {
    return h2::vcall<uint32_t>(self, 48, 1u);
}

} // namespace h2::impl
