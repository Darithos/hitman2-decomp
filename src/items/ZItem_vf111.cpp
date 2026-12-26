// ZItem vtable slot 111 -- 0x004735B0 -- base-class part, then (if obj->vf115(0x1007D1) says yes) copy two dwords from obj. Returns the vf115 result.
//
//   uint32_t __thiscall ZItem_vf111(ZItem* this, ZGEOM* obj);      // RET 4; EAX = the vf115 result (all 32 bits)
//
// 1. 0x0043F960 (thiscall, ECX = this) with (obj)                                    (result ignored)
// 2. r = obj->vf115(0x1007D1)   (virtual slot 115 = +0x1CC; vtable pointer read AFTER step 1); only AL of r is tested
// 3. if AL(r) != 0:  this->0x60 = obj->0x60;  this->0x64 = obj->0x64
// EAX at the RET is r on both paths (the original only loads ECX/EDX in the copy): the original is not void.
//
// Verified in the function lab (tests/lab/ZItem_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItem_vf111(void* self, void* /*edx*/, void* obj) {
    h2::callThis<uint32_t>(0x0043F960, self, obj);
    const uint32_t r = h2::vcall<uint32_t>(obj, 115, 0x001007D1u);
    if ((r & 0xFFu) != 0) {
        wr<uint32_t>(self, 0x60, rd<uint32_t>(obj, 0x60));
        wr<uint32_t>(self, 0x64, rd<uint32_t>(obj, 0x64));
    }
    return r;
}

} // namespace h2::impl
