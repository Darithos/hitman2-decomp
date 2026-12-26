// ZCubeGridParticles constructor -- 0x004491F0 -- run the ZCubeGrid constructor 0x00438A60 with the same three arguments, then clear four fields and set the vtable.
//
//   ZCubeGridParticles* __thiscall ZCubeGridParticles_ctor(ZCubeGridParticles* this, uint32_t a1, uint32_t a2, uint32_t a3);        // RET 12; EAX = this (ALWAYS)
//
// 0x00438A60(this, a1, a2, a3)           (__thiscall, RET 12; the three arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x48 = this->0x4C = this->0x50 = this->0x54 = 0
// this->0x00 = 0x00644530                (vtable of ZCubeGridParticles)
// this->0x44 = 0xA0A0A0A0
// All stores come AFTER the base constructor call (the order of the stores is not observable: they do not overlap). Returns this (`mov eax, esi`).
// Verified in the function lab (tests/lab/ZCubeGridParticles_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZCubeGridParticles_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00438A60, self, a1, a2, a3);
    wr<uint32_t>(self, 0x48, 0u);
    wr<uint32_t>(self, 0x4C, 0u);
    wr<uint32_t>(self, 0x50, 0u);
    wr<uint32_t>(self, 0x54, 0u);
    wr<uint32_t>(self, 0x00, 0x00644530u);
    wr<uint32_t>(self, 0x44, 0xA0A0A0A0u);
    return self;
}

} // namespace h2::impl
