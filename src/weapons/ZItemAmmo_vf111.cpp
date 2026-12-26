// ZItemAmmo vtable slot 111 -- 0x00478390 -- copy the item properties from another item; when it is also a ZItemAmmo (type id 0x1007D8) copy the ammo count (+0x82).
//
//   uint32_t __thiscall ZItemAmmo_vf111(ZItemAmmo* this, ZItemAmmo* src);                // RET 4; EAX = the full result of src.vf115(0x1007D8)
//
// 0x004735B0(this, src)                             (__thiscall, the ZItem base copy; result ignored)
// r = src.vf115(0x1007D8);                          (virtual slot 0x1CC/4; only AL is tested, the whole EAX is what the RET leaves)
// if (AL(r) != 0) this->0x82 = src->0x82;           (src->0x82 is read AFTER the call)
// return r;
// Verified in the function lab (tests/lab/ZItemAmmo_vf111.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemAmmo_vf111(void* self, void* /*edx*/, void* src) {
    h2::callThis<void>(0x004735B0, self, src);
    const uint32_t r = h2::vcall<uint32_t>(src, 115, 0x001007D8u);
    if ((r & 0xFFu) != 0u) wr<uint32_t>(self, 0x82, rd<uint32_t>(src, 0x82));
    return r;
}

} // namespace h2::impl
