// ZScrollArea::vf215 -- 0x004C22A0 -- copy two dwords from `src` to this+0xB0 / +0xB4, tell this about the object at this+0xA8 (vf210) when there is one, then vf211().
//
//   uint32_t __thiscall ZScrollArea_vf215(ZScrollArea* this, const void* src);                         // RET 4; RETURNS the vf211 result (callers use it)
//
// this->0xB0 = src[0];  s1 = src[1];  o = this->0xA8;  this->0xB4 = s1;  if (o) this.vf210(o);  return this.vf211();   // read / write interleaved, like the original
// The original leaves the result of the last call (vf211) in EAX; the vf210 result is overwritten.
// Verified in the function lab (tests/lab/ZScrollArea_vf215.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollArea_vf215(void* self, void* /*edx*/, const void* src) {
    wr<uint32_t>(self, 0xB0, rd<uint32_t>(src, 0));
    const uint32_t s1 = rd<uint32_t>(src, 4);
    void* const obj = rdp(self, 0xA8);
    wr<uint32_t>(self, 0xB4, s1);
    if (obj != nullptr) h2::vcall<void>(self, 210, static_cast<const void*>(obj));
    return h2::vcall<uint32_t>(self, 211);
}

} // namespace h2::impl
