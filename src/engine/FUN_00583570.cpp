// FUN_00583570 -- 0x00583570 -- constructor of a script interface object (twin of FUN_005800d0): this[1] = 1, this[2] = 0, vtable = 0x0065D9B0, returns this. The stack argument is never read.
// Called once, from FUN_005836A0 (0x005836BE).
//
//   ZScriptInterface* __thiscall FUN_00583570(ZScriptInterface* this, uint32_t /*unused*/);     // RET 4; EAX = this (all of EAX)
//
//   [this+4] = 1;  [this+8] = 0;  [this] = 0x0065D9B0;      // the vtable the constructor STORES (slot 0 = scalar deleting dtor 0x005835A0, slot 1 = 0x00583700)
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00583570.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall FUN_00583570(void* self, void* /*edx*/, uint32_t /*unused*/) {
    wr<uint32_t>(self, 4, 1u);
    wr<uint32_t>(self, 8, 0u);
    wr<uint32_t>(self, 0, 0x0065D9B0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
