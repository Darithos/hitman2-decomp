// Particle_Init -- 0x004DF050 -- particle3.cpp: store one vector (a, 3 dwords) twice and a second vector (b, 3 dwords) plus one extra dword into the object.
//
//   uint32_t __thiscall Particle_Init(void* this, const uint32_t* a, const uint32_t* b, uint32_t c);   // RET 12 (the callers pop 3 stack arguments); ECX = this
//
//   this+0x0C..0x14 = a[0..2];   this+0x18..0x20 = a[0..2] (a is READ AGAIN, in this order: a[0] a[1] a[2] a[0] a[1] a[2]);
//   this+0x24 = b[0]; this+0x28 = b[1]; this+0x2C = b[2]; this+0x30 = c;
//   EAX = b[2] (the dword loaded last into EAX by `mov eax,[eax+8]`, all 32 bits).
//
// The reads and the writes are done one by one in the original's order (a may alias this+0x0C.. in a caller). No call, no global.
// Verified in the function lab (tests/lab/Particle_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall Particle_Init(void* self, void* /*edx*/, const void* a, const void* b, uint32_t c) {
    h2::wr<uint32_t>(self, 0x0C, h2::rd<uint32_t>(a, 0));
    h2::wr<uint32_t>(self, 0x10, h2::rd<uint32_t>(a, 4));
    h2::wr<uint32_t>(self, 0x14, h2::rd<uint32_t>(a, 8));
    h2::wr<uint32_t>(self, 0x18, h2::rd<uint32_t>(a, 0));
    h2::wr<uint32_t>(self, 0x1C, h2::rd<uint32_t>(a, 4));
    h2::wr<uint32_t>(self, 0x20, h2::rd<uint32_t>(a, 8));
    h2::wr<uint32_t>(self, 0x24, h2::rd<uint32_t>(b, 0));
    h2::wr<uint32_t>(self, 0x28, h2::rd<uint32_t>(b, 4));
    const uint32_t b2 = h2::rd<uint32_t>(b, 8);
    h2::wr<uint32_t>(self, 0x2C, b2);
    h2::wr<uint32_t>(self, 0x30, c);
    return b2;
}

} // namespace h2::impl
