// ZItemWeapon vtable slot 205 -- 0x00476F80 -- if slot 206 returns non-zero, store the low byte of the argument at this->+0xEE.
//
//   uint32_t __thiscall ZItemWeapon_vf205(ZItemWeapon* this, uint32_t value);   // RET 4; returns the result of the virtual call (EAX is left as it was)
//
// r = vcall(this, slot 206);  if (r != 0) this->+0xEE = (uint8_t) value;  return r.
// Verified in the function lab (tests/lab/ZItemWeapon_vf205.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf205(void* self, void* /*edx*/, uint32_t value) {
    const uint32_t r = h2::vcall<uint32_t>(self, 206);
    if (r != 0) wr<uint8_t>(self, 0xEE, static_cast<uint8_t>(value));
    return r;
}

} // namespace h2::impl
