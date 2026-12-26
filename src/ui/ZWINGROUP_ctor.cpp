// ZWINGROUP constructor -- 0x004B9010 -- run the ZGROUP constructor on the object, then set the ZWINGROUP fields: +0x5C = 0 and the vtable (+0x00) = 0x0064EF70.
//
//   ZWINGROUP* __thiscall ZWINGROUP_ctor(ZWINGROUP* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12, returns this in EAX
//
// 1. 0x0043EFB0 (ZGROUP_ctor, __thiscall, RET 12 = 3 stack dwords) is called on `this` with (a1, a2, a3), in that order; its result is ignored.
// 2. this->0x5C = 0, then this->0x00 = 0x0064EF70 (both AFTER the call: the base constructor writes its own vtable and fields first).
// 3. EAX = this (a copy of ECX kept in ESI across the call), NOT the result of 0x0043EFB0.
// Verified in the function lab (tests/lab/ZWINGROUP_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINGROUP_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043EFB0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x5C, 0);
    wr<uint32_t>(self, 0x00, 0x0064EF70);
    return self;
}

} // namespace h2::impl
