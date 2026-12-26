// ZGROUP::ZGROUP (constructor) -- 0x0043EFB0 -- run the ZGEOM base constructor with the three arguments, then set up the ZGROUP fields.
//
//   ZGROUP* __thiscall ZGROUP_ctor(ZGROUP* this, uint32_t a, uint32_t b, uint32_t c);                 // RET 0xC; EAX = this (ALWAYS)
//
// 0x0043BAF0(this, a, b, c)      (__thiscall, 3 stack args: the ZGEOM base constructor; its result is ignored)
// then, in this order: this+0x38 = this+0x44 = this+0x3C = this+0x40 = 0;  vtable (this+0x00) = 0x006417B0;  this+0x34 = 0xFFFFFFFF;
//   this+0x30 = 0x03000000;  this+0x58 = 0x3F800000 (1.0f);  this+0x18 .. this+0x2C (six dwords) = 0.
// return this;
//
// The stores come AFTER the base constructor on purpose: the base constructor writes the vtable and other fields of the same object.
// Verified in the function lab (tests/lab/ZGROUP_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_ctor(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    h2::callThis<uint32_t>(0x0043BAF0, self, a, b, c);
    wr<uint32_t>(self, 0x38, 0u);
    wr<uint32_t>(self, 0x44, 0u);
    wr<uint32_t>(self, 0x3C, 0u);
    wr<uint32_t>(self, 0x40, 0u);
    wr<uint32_t>(self, 0x00, 0x006417B0u);
    wr<uint32_t>(self, 0x34, 0xFFFFFFFFu);
    wr<uint32_t>(self, 0x30, 0x03000000u);
    wr<uint32_t>(self, 0x58, 0x3F800000u);
    wr<uint32_t>(self, 0x18, 0u);
    wr<uint32_t>(self, 0x1C, 0u);
    wr<uint32_t>(self, 0x20, 0u);
    wr<uint32_t>(self, 0x24, 0u);
    wr<uint32_t>(self, 0x28, 0u);
    wr<uint32_t>(self, 0x2C, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
