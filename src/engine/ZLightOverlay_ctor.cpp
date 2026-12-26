// ZLightOverlay constructor -- 0x0047AD40 -- runs the base-class constructor 0x00455100 with the same three arguments, then installs the vtable and the default fields.
//
//   ZLightOverlay* __thiscall ZLightOverlay_ctor(ZLightOverlay* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x00455100, this, a1, a2, a3)      (base constructor, RET 12; its result is ignored)
// 2. after it, in this order:  *(uint32_t*)this = 0x0064A8B8 (vtable);  +0x18 = 0x42C80000 (100.0f);  +0x20 = 0x3F000000 (0.5f);  +0x1C = 0x3F800000 (1.0f);  +0x88 = 0
// 3. EAX = this (ESI = ECX at entry)
// Verified in the function lab (tests/lab/ZLightOverlay_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLightOverlay_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x0064A8B8u);
    wr<uint32_t>(self, 0x18, 0x42C80000u);
    wr<uint32_t>(self, 0x20, 0x3F000000u);
    wr<uint32_t>(self, 0x1C, 0x3F800000u);
    wr<uint32_t>(self, 0x88, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
