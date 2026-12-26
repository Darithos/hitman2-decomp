// ZCONTROL::vf199 -- 0x004BFCA0 -- vf180(1) unless bit 1 of the byte at this->0x6C is set; always reports false.
//
//   bool __thiscall ZCONTROL_vf199(ZCONTROL* this, uint32_t);                                         // RET 4 (the argument is not read); AL = 0 (the rest of EAX is whatever was left over)
//
// if (!(this->0x6C & 2)) this.vf180(1);  return false;
// Verified in the function lab (tests/lab/ZCONTROL_vf199.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZCONTROL_vf199(void* self, void* /*edx*/, uint32_t) {
    if ((rd<uint8_t>(self, 0x6C) & 2u) == 0) h2::vcall<void>(self, 180, 1u);
    return false;
}

} // namespace h2::impl
