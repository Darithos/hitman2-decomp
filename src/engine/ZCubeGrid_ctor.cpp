// ZCubeGrid constructor -- 0x00438A60 -- run the base (ZSTDOBJ-side) constructor 0x00455100 with the same three arguments, then set the vtable and the fields.
//
//   ZCubeGrid* __thiscall ZCubeGrid_ctor(ZCubeGrid* this, uint32_t a1, uint32_t a2, uint32_t a3);        // RET 12; EAX = this (ALWAYS: `mov eax, esi` at the end)
//
// 0x00455100(this, a1, a2, a3)           (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x00 = 0x00640A80                (vtable of ZCubeGrid)
// this->0x18 = this->0x1C = this->0x20 = 0x42C80000 (100.0f)
// this->0x24 = this->0x28 = this->0x2C = 0
// this->0x40 = 0;  this->0x3C = 0        (in this order)
// All stores come AFTER the base constructor call (it writes its own vtable 0x00646078 into the first dword). Returns this.
// Verified in the function lab (tests/lab/ZCubeGrid_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZCubeGrid_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x00640A80u);
    wr<uint32_t>(self, 0x18, 0x42C80000u);
    wr<uint32_t>(self, 0x1C, 0x42C80000u);
    wr<uint32_t>(self, 0x20, 0x42C80000u);
    wr<uint32_t>(self, 0x24, 0u);
    wr<uint32_t>(self, 0x28, 0u);
    wr<uint32_t>(self, 0x2C, 0u);
    wr<uint32_t>(self, 0x40, 0u);
    wr<uint32_t>(self, 0x3C, 0u);
    return self;
}

} // namespace h2::impl
