// ZItemWeapon vtable slot 214 ("Reload") -- 0x00477150 -- tail call of virtual slot 205 with 1.
//
//   uint32_t __thiscall ZItemWeapon_vf214_Reload(ZItemWeapon* this);         // RET; whatever slot 205 returns is returned unchanged
//
// return vcall(this, slot 205, 1). Verified in the function lab (tests/lab/ZItemWeapon_vf214_Reload.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf214_Reload(void* self, void* /*edx*/) {
    return h2::vcall<uint32_t>(self, 205, 1u);
}

} // namespace h2::impl
