// ZSHOTOBJ vtable slot 128 -- 0x00486500 -- reset the shot state and load its origin from the owner object at this->+0x08.
//
//   uint32_t __thiscall ZSHOTOBJ_vf128(ZSHOTOBJ* this);                      // RET; RETURNS (EAX) the dword read from o->+0x2C (the value stored to +0x4D; callers use it)
//
// +0x24, +0x30, +0x2C, +0x34, +0x38, +0x3C = 0 (dwords, in this order), byte +0x40 = 0, then  o = this->+0x08;  this->+0x20 = 1.0f;
// this->+0x28 = 20000.0f (0x469C4000);  this->+0x45 = o->+0x24;  +0x49 = o->+0x28;  +0x4D = o->+0x2C;  this->+0x51 = (float at +0x20) * 500.0
// (the float at 0x006412F4). Everything in this order, so an owner that overlaps this object behaves as in the original.
// Verified in the function lab (tests/lab/ZSHOTOBJ_vf128.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSHOTOBJ_vf128(void* self, void* /*edx*/) {
    wr<uint32_t>(self, 0x24, 0);
    wr<uint32_t>(self, 0x30, 0);
    wr<uint32_t>(self, 0x2C, 0);
    wr<uint32_t>(self, 0x34, 0);
    wr<uint32_t>(self, 0x38, 0);
    wr<uint32_t>(self, 0x3C, 0);
    wr<uint8_t>(self, 0x40, 0);
    const void* o = rdp(self, 0x08);
    wr<uint32_t>(self, 0x20, 0x3F800000u);
    wr<uint32_t>(self, 0x28, 0x469C4000u);
    wr<uint32_t>(self, 0x45, rd<uint32_t>(o, 0x24));
    wr<uint32_t>(self, 0x49, rd<uint32_t>(o, 0x28));
    const uint32_t oz = rd<uint32_t>(o, 0x2C);                      // MOV EAX,[EAX+8]: stays in EAX through the float tail
    wr<uint32_t>(self, 0x4D, oz);
    wr<float>(self, 0x51, static_cast<float>(static_cast<double>(rd<float>(self, 0x20)) * 500.0f));
    return oz;
}

} // namespace h2::impl
