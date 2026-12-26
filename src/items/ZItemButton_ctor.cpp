// ZItemButton constructor -- 0x00478170 -- runs the base-class constructor 0x004732E0 with the same three arguments, then clears two fields and installs the vtable 0x00649708.
//
//   ZItemButton* __thiscall ZItemButton_ctor(ZItemButton* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x004732E0, this, a1, a2, a3)      (base ctor, RET 12; its result is ignored)
// 2. *(uint32_t*)(this + 0x82) = 0;  *(uint16_t*)(this + 0x86) = 0;
// 3. *(uint32_t*)this = 0x00649708               (written AFTER the base call, so it overwrites whatever the base ctor stored at +0)
// 4. EAX = this (ESI = ECX at entry)
// Verified in the function lab (tests/lab/ZItemButton_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemButton_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004732E0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x82, 0u);
    wr<uint16_t>(self, 0x86, 0);
    wr<uint32_t>(self, 0x0, 0x00649708u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
