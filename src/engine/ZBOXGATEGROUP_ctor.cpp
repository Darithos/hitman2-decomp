// ZBOXGATEGROUP constructor -- 0x0042F640 -- run the base constructor 0x0043EFB0 with the same three arguments, then set the ZBOXGATEGROUP vtable and clear the box fields.
//
//   ZBOXGATEGROUP* __thiscall ZBOXGATEGROUP_ctor(ZBOXGATEGROUP* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x0043EFB0(this, a1, a2, a3)        (__thiscall, RET 12; the arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x00 = 0x00640300             (vtable of ZBOXGATEGROUP)
// this->0x5C .. 0x78 (8 dwords) = 0   (+0x5C, +0x60, +0x64, +0x68, +0x6C, +0x70, +0x74, +0x78)
// this->0x7C (one byte) = 0
// All stores come AFTER the base constructor call. EAX = this (`mov eax,esi`); the callee result does not reach EAX.
// Verified in the function lab (tests/lab/ZBOXGATEGROUP_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZBOXGATEGROUP_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043EFB0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x00640300u);
    wr<uint32_t>(self, 0x5C, 0u);
    wr<uint32_t>(self, 0x60, 0u);
    wr<uint32_t>(self, 0x64, 0u);
    wr<uint32_t>(self, 0x68, 0u);
    wr<uint32_t>(self, 0x6C, 0u);
    wr<uint32_t>(self, 0x70, 0u);
    wr<uint32_t>(self, 0x74, 0u);
    wr<uint32_t>(self, 0x78, 0u);
    wr<uint8_t>(self, 0x7C, 0u);
    return self;
}

} // namespace h2::impl
