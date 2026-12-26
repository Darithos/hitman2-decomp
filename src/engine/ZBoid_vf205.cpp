// ZBoid::vf205 -- 0x004F6370 -- vf211(), vf63(0x10), then clear the (unaligned) dword at this+0x12F.
//
//   uint32_t __thiscall ZBoid_vf205(ZBoid* this);                                                     // RET; EAX = the result of the vf63 call (callers use it)
//
// this.vf211();  r = this.vf63(0x10);  this->0x12F = 0;  return r;
// The original ends with the vf63 call followed only by a store, so the callee's EAX reaches the caller unchanged (8 call sites read it).
// Verified in the function lab (tests/lab/ZBoid_vf205.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoid_vf205(void* self, void* /*edx*/) {
    h2::vcall<void>(self, 211);
    const uint32_t r = h2::vcall<uint32_t>(self, 63, 0x10u);
    wr<uint32_t>(self, 0x12F, 0);
    return r;
}

} // namespace h2::impl
