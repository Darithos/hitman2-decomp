// ZItemAmmo constructor -- 0x00478300 -- runs the base-class constructor 0x004732E0 with the same three arguments, then installs the vtable 0x00649A08 and clears this+0x82.
//
//   ZItemAmmo* __thiscall ZItemAmmo_ctor(ZItemAmmo* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x004732E0, this, a1, a2, a3)      (base ctor, RET 12; its result is ignored)
// 2. *(uint32_t*)this = 0x00649A08               (written AFTER the base call, so it overwrites whatever the base ctor stored at +0)
// 3. *(uint32_t*)(this + 0x82) = 0
// 4. EAX = this (ESI = ECX at entry)
// Verified in the function lab (tests/lab/ZItemAmmo_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZItemAmmo_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004732E0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x0, 0x00649A08u);
    wr<uint32_t>(self, 0x82, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
