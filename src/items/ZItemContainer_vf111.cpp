// ZItemContainer vtable slot 111 -- 0x00478E70 -- base-class part, then a virtual call on the argument object.
//
//   uint32_t __thiscall ZItemContainer_vf111(ZItemContainer* this, ZGEOM* obj);      // RET 4
//
// 1. 0x004735B0 (thiscall, ECX = this) with (obj)                                       (result ignored)
// 2. obj->vf115(0x1007DA)   (virtual slot 115 = +0x1CC; the vtable pointer of obj is read AFTER step 1 returned)
// Returns EAX = the result of the virtual call (the original is not void).
//
// Verified in the function lab (tests/lab/ZItemContainer_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemContainer_vf111(void* self, void* /*edx*/, void* obj) {
    h2::callThis<uint32_t>(0x004735B0, self, obj);
    return h2::vcall<uint32_t>(obj, 115, 0x001007DAu);
}

} // namespace h2::impl
