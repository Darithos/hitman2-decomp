// ZWINOBJ::vf147 -- 0x004BA0E0 -- when this->0x1C < 7 (unsigned) call vf137(this->0x1C, this->0x94).
//
//   uint32_t __thiscall ZWINOBJ_vf147(ZWINOBJ* this);                                                 // RET; EAX: v >= 7 -> v (this->0x1C), else the result of the vf137 call (callers use it)
//
// v = this->0x1C;  if (v >= 7) return v;  return this.vf137(v, (uint32_t)(uint8_t)this->0x94);
// Verified in the function lab (tests/lab/ZWINOBJ_vf147.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJ_vf147(void* self, void* /*edx*/) {
    const uint32_t v = rd<uint32_t>(self, 0x1C);
    if (v >= 7u) return v;
    return h2::vcall<uint32_t>(self, 137, v, static_cast<uint32_t>(rd<uint8_t>(self, 0x94)));
}

} // namespace h2::impl
