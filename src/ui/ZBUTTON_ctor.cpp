// ZBUTTON constructor -- 0x004BEA00 -- runs the base-class constructor 0x004BEF40 (ZCONTROL_ctor) with the same three arguments, then sets four fields and installs the vtable 0x00650000.
//
//   ZBUTTON* __thiscall ZBUTTON_ctor(ZBUTTON* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x004BEF40, this, a1, a2, a3)      (base ctor, RET 12; its result is ignored)
// 2. *(uint32_t*)(this + 0xA4) = 0;  *(uint32_t*)(this + 0xB0) = 0;  *(uint32_t*)(this + 0xAC) = 0;  *(uint32_t*)this = 0x00650000;  *(uint32_t*)(this + 0xA8) = 1
//    (all five stores come AFTER the base call, so they overwrite whatever the base ctor stored there, e.g. its own vtable at +0)
// 3. EAX = this (ESI = ECX at entry)
// Verified in the function lab (tests/lab/ZBUTTON_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBUTTON_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004BEF40, self, a1, a2, a3);
    wr<uint32_t>(self, 0xA4, 0u);
    wr<uint32_t>(self, 0xB0, 0u);
    wr<uint32_t>(self, 0xAC, 0u);
    wr<uint32_t>(self, 0x0, 0x00650000u);
    wr<uint32_t>(self, 0xA8, 1u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
