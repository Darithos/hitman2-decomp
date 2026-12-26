// ZItemWeapon vtable slot 218 -- 0x00477280 -- call virtual slot 63 with 0x10, then clear the dword at this->+0x9E.
//
//   uint32_t __thiscall ZItemWeapon_vf218(ZItemWeapon* this);                // RET; the result of the virtual call stays in EAX
//
// r = vcall(this, slot 63, 0x10);  this->+0x9E = 0;  return r.
// Verified in the function lab (tests/lab/ZItemWeapon_vf218.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf218(void* self, void* /*edx*/) {
    const uint32_t r = h2::vcall<uint32_t>(self, 63, 0x10u);
    wr<uint32_t>(self, 0x9E, 0);
    return r;
}

} // namespace h2::impl
