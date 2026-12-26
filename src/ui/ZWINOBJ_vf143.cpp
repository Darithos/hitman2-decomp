// ZWINOBJ::vf143 -- 0x004BA220 -- set the dword at this+0x20; when it changed, notify via vf131 and mark it changed (this->0x95).
//
//   uint32_t __thiscall ZWINOBJ_vf143(ZWINOBJ* this, uint32_t value);                                  // RET 4; EAX: unchanged -> value (arg1), else the result of the vf131 call (callers use it)
//
// if (value == this->0x20) return value;  this->0x20 = value;  r = this.vf131();  this->0x95 = 1;  return r;   // the flag is set AFTER the call here
// Verified in the function lab (tests/lab/ZWINOBJ_vf143.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJ_vf143(void* self, void* /*edx*/, uint32_t value) {
    if (value == rd<uint32_t>(self, 0x20)) return value;
    wr<uint32_t>(self, 0x20, value);
    const uint32_t r = h2::vcall<uint32_t>(self, 131);
    wr<uint8_t>(self, 0x95, 1);
    return r;
}

} // namespace h2::impl
