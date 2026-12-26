// CHM2ButtonCustom constructor -- 0x00534600 -- run the base (CHM2Button) constructor 0x005342C0 with the same three arguments, then set the CHM2ButtonCustom vtables.
//
//   CHM2ButtonCustom* __thiscall CHM2ButtonCustom_ctor(CHM2ButtonCustom* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x005342C0(this, a1, a2, a3)           (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x00 = 0x0065A788                (vtable of CHM2ButtonCustom)
// this->0xB4 = 0x0065A778                (vtable of the CHM2Button part at +0xB4)
// The stores come AFTER the base constructor call (it writes the same dwords itself, with its own vtables). Returns this (`mov eax, esi`).
// Verified in the function lab (tests/lab/CHM2ButtonCustom_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall CHM2ButtonCustom_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x005342C0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x0065A788u);
    wr<uint32_t>(self, 0xB4, 0x0065A778u);
    return self;
}

} // namespace h2::impl
