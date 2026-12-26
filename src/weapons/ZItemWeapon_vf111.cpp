// ZItemWeapon vtable slot 111 -- 0x00475D40 -- copy a weapon from another one: base part, then the dword at +0x92 when the source answers vf115(0x1007D2) with AL != 0.
//
//   uint32_t __thiscall ZItemWeapon_vf111(ZItemWeapon* this, ZItemWeapon* src);    // RET 4
//
// 0x004735B0.thiscall(this, src);                         // ZItem_vf111 (base part)
// r = src.vf115(0x1007D2);                                // slot 0x1CC/4, called on src
// if ((r & 0xFF) != 0) this->0x92 = src->0x92;            // src->0x92 is read after the call
// return r;                                               // EAX = the full vf115 result on both paths (nothing overwrites EAX afterwards)
// Verified in the function lab (tests/lab/ZItemWeapon_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemWeapon_vf111(void* self, void* /*edx*/, void* src) {
    h2::callThis<uint32_t>(0x004735B0, self, src);
    const uint32_t r = h2::vcall<uint32_t>(src, 115, 0x001007D2u);
    if ((r & 0xFFu) != 0) wr<uint32_t>(self, 0x92, rd<uint32_t>(src, 0x92));
    return r;
}

} // namespace h2::impl
