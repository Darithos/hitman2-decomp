// ZItemContainer vtable slot 178 -- 0x004793B0 -- is `obj` an instance of this class?  `this` is not used.
// 
//   bool __thiscall ZItemContainer_vf178(ZItemContainer* this, ZGEOM* obj);                        // RET 4
// 
// obj == null -> false; otherwise obj->classInfo (the pointer at +0x0C) has a type id at +0x23: the answer is (typeId == 0x1007D9).
//
// Verified in the function lab (tests/lab/ZItemContainer_vf178.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZItemContainer_vf178(void* /*self*/, void* /*edx*/, const void* obj) {
    if (!obj) return false;
    return rd<uint32_t>(rdp(obj, 0xC), 0x23) == 0x1007D9;
}

} // namespace h2::impl
