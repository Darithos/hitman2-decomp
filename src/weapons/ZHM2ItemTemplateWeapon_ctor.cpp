// ZHM2ItemTemplateWeapon_ctor -- 0x00503E00 -- constructor: runs the base-class constructor 0x00474C60 with the same three arguments, then installs the vtable 0x00656AE0.
//
//   ZHM2ItemTemplateWeapon* __thiscall ZHM2ItemTemplateWeapon_ctor(ZHM2ItemTemplateWeapon* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x00474C60, this, a1, a2, a3)      (base ctor, RET 12; its result is ignored)
// 2. *(uint32_t*)this = 0x00656AE0               (written AFTER the base call, so it overwrites whatever the base ctor stored at +0)
// 3. EAX = this (ESI = ECX at entry)
// Verified in the function lab (tests/lab/ZHM2ItemTemplateWeapon_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZHM2ItemTemplateWeapon_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00474C60, self, a1, a2, a3);
    wr<uint32_t>(self, 0x0, 0x00656AE0u);
    return self;
}

} // namespace h2::impl
