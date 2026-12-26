// ZScrollbar_ctor -- 0x004BFD30 -- constructor: run the ZCONTROL constructor 0x004BEF40, zero the scroll state, install the ZScrollbar vtable.
//
//   ZScrollbar* __thiscall ZScrollbar_ctor(ZScrollbar* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 0x004BEF40(this, a1, a2, a3)  (__thiscall, RET 12; the three arguments are forwarded unchanged and in order; its result is ignored: EAX is overwritten by XOR EAX,EAX)
// then, in this order: +0xBC=0 +0xC4=0 +0xB4=0 +0xB8=0 +0xA8=0 +0xAC=0 +0xB0=0 +0xC0=0 (dwords), byte +0xC8=0, vtable (+0x00) = 0x00650688, +0xA4 = 1 (dword).
// Returns `this` (MOV EAX,ESI right before the POP/RET): callers read it, so it is not void. Verified in the function lab (tests/lab/ZScrollbar_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZScrollbar_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004BEF40, self, a1, a2, a3);
    wr<uint32_t>(self, 0xBC, 0u);
    wr<uint32_t>(self, 0xC4, 0u);
    wr<uint32_t>(self, 0xB4, 0u);
    wr<uint32_t>(self, 0xB8, 0u);
    wr<uint32_t>(self, 0xA8, 0u);
    wr<uint32_t>(self, 0xAC, 0u);
    wr<uint32_t>(self, 0xB0, 0u);
    wr<uint32_t>(self, 0xC0, 0u);
    wr<uint8_t>(self, 0xC8, 0u);
    wr<uint32_t>(self, 0x00, 0x00650688u);
    wr<uint32_t>(self, 0xA4, 1u);
    return self;
}

} // namespace h2::impl
