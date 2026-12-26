// ZTemplate vtable slot 111 -- 0x00442280 -- base-class part (a copy of the argument object's state), then a virtual call on the argument object.
//
//   uint32_t __thiscall ZTemplate_vf111(ZTemplate* this, ZGEOM* obj);      // RET 4
//
// 1. 0x0043F960 (thiscall, ECX = this = the ECX at entry, which the original never overwrites) with (obj)     (result ignored)
// 2. obj->vf115(0x001000E9)   (virtual slot 115 = +0x1CC; the vtable pointer of obj is read AFTER step 1 returned)
// Returns EAX = the result of the virtual call (the original is not void).
//
// Verified in the function lab (tests/lab/ZTemplate_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTemplate_vf111(void* self, void* /*edx*/, void* obj) {
    h2::callThis<uint32_t>(0x0043F960, self, obj);
    return h2::vcall<uint32_t>(obj, 115, 0x001000E9u);
}

} // namespace h2::impl
