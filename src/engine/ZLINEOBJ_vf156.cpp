// ZLINEOBJ::vf156 -- 0x004C0870 -- set the dword at this+0x12C; when this+0x128 is non-zero run vf153().
//
//   uint32_t __thiscall ZLINEOBJ_vf156(ZLINEOBJ* this, uint32_t value);                                // RET 4; RETURNS the vf153 result, or 0 (this->0x128) when it is not called
//
// this->0x12C = value;  if (this->0x128) return this.vf153();  return 0;
// The original leaves EAX = the dword loaded from this->0x128 (zero on the skip path) or the result of the vf153 call; callers use it.
// Verified in the function lab (tests/lab/ZLINEOBJ_vf156.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLINEOBJ_vf156(void* self, void* /*edx*/, uint32_t value) {
    wr<uint32_t>(self, 0x12C, value);
    const uint32_t f = rd<uint32_t>(self, 0x128);
    if (f != 0) return h2::vcall<uint32_t>(self, 153);
    return f;                                                      // EAX still holds the (zero) field value
}

} // namespace h2::impl
