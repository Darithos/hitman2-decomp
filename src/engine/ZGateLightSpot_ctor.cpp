// ZGateLightSpot constructor -- 0x00443E80 -- run the base (ZSPOTLIGHT) constructor 0x00442E10 with the same three arguments, then set the ZGateLightSpot vtable.
//
//   ZGateLightSpot* __thiscall ZGateLightSpot_ctor(ZGateLightSpot* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x00442E10(this, a1, a2, a3)     (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x00 = 0x00642F30          (vtable of ZGateLightSpot; stored AFTER the base constructor call)
// Returns this (`mov eax, esi`).
// Verified in the function lab (tests/lab/ZGateLightSpot_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZGateLightSpot_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00442E10, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x00642F30u);
    return self;
}

} // namespace h2::impl
