// ZScrollbar::vf207 -- 0x004C0210 -- set the dword at this->0xC0 and run vf205().
//
//   uint32_t __thiscall ZScrollbar_vf207(ZScrollbar* this, uint32_t value);                            // RET 4; RETURNS the result of the vf205 call (callers use it)
//
// this->0xC0 = value;  return this.vf205();                                                              // EAX = the vf205 result, passed straight through
// Verified in the function lab (tests/lab/ZScrollbar_vf207.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollbar_vf207(void* self, void* /*edx*/, uint32_t value) {
    wr<uint32_t>(self, 0xC0, value);
    return h2::vcall<uint32_t>(self, 205);
}

} // namespace h2::impl
