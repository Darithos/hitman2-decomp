// ZWINDOWS::vf199 -- 0x004BD150 -- set the byte at this->0x5F5 (from the low byte of the argument), notify through vf198 and return the previous value.
//
//   uint8_t __thiscall ZWINDOWS_vf199(ZWINDOWS* this, uint32_t value);                                 // RET 4; the old byte in AL
//
// old = this->0x5F5;  this->0x5F5 = (uint8_t)value;  this.vf198((uint32_t)this->0x5F4);  return old;
// Verified in the function lab (tests/lab/ZWINDOWS_vf199.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint8_t __fastcall ZWINDOWS_vf199(void* self, void* /*edx*/, uint32_t value) {
    const uint8_t old = rd<uint8_t>(self, 0x5F5);
    wr<uint8_t>(self, 0x5F5, static_cast<uint8_t>(value));
    h2::vcall<void>(self, 198, static_cast<uint32_t>(rd<uint8_t>(self, 0x5F4)));
    return old;
}

} // namespace h2::impl
