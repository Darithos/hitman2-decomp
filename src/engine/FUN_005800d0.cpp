// FUN_005800d0 -- 0x005800D0 -- constructor of the Scene script interface object: this[1] = 1, this[2] = 0, vtable = 0x0065D968, returns this. The stack argument is never read.
// Called once, from FUN_00580200 (0x0058021E: `mov ecx,eax ; call`).
//
//   ZScriptSceneInterface_t* __thiscall FUN_005800d0(ZScriptSceneInterface_t* this, uint32_t /*unused*/);     // RET 4; EAX = this (all of EAX)
//
//   [this+4] = 1;  [this+8] = 0;  [this] = 0x0065D968;      // the vtable the constructor STORES (slot 0 = scalar deleting dtor 0x00580100, slot 5 = dispatcher 0x005808B0)
//   return this;
//
// Verified in the function lab (tests/lab/FUN_005800d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall FUN_005800d0(void* self, void* /*edx*/, uint32_t /*unused*/) {
    wr<uint32_t>(self, 4, 1u);
    wr<uint32_t>(self, 8, 0u);
    wr<uint32_t>(self, 0, 0x0065D968u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
