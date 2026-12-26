// ZScrollArea::vf214 -- 0x004C2270 -- store an int as a float at this+0xB0, tell this about the object at this+0xA8 (vf210) when there is one, then vf211().
//
//   uint32_t __thiscall ZScrollArea_vf214(ZScrollArea* this, int32_t value);                                     // RET 4; RETURNS the result of the vf211 call (callers use it)
//
// this->0xB0 = (float)value;  o = this->0xA8;  if (o) this.vf210(o);  return this.vf211();                       // EAX = the vf211 result (the vf210 result is dropped)
// Verified in the function lab (tests/lab/ZScrollArea_vf214.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollArea_vf214(void* self, void* /*edx*/, int32_t value) {
    void* const obj = rdp(self, 0xA8);
    wr<float>(self, 0xB0, static_cast<float>(value));
    if (obj != nullptr) h2::vcall<void>(self, 210, static_cast<const void*>(obj));
    return h2::vcall<uint32_t>(self, 211);
}

} // namespace h2::impl
