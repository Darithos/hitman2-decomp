// CMAINCAMERACONTROL_SetBaseViewport -- 0x004C7240 -- copy a 3-dword vector from `src` into this+0x78 / +0x7C / +0x80.
//
//   uint32_t __thiscall CMAINCAMERACONTROL_SetBaseViewport(void* this, const void* src);   // RET 4; EAX = src[2] (`mov eax,[eax+8]`, the last dword loaded; all of EAX)
//
// The three dwords are moved as plain integer loads/stores in the order +0, +4, +8 (no x87). Verified in the function lab (tests/lab/CMAINCAMERACONTROL_SetBaseViewport.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall CMAINCAMERACONTROL_SetBaseViewport(void* self, void* /*edx*/, const void* src) {
    wr<uint32_t>(self, 0x78, rd<uint32_t>(src, 0));
    wr<uint32_t>(self, 0x7C, rd<uint32_t>(src, 4));
    const uint32_t z = rd<uint32_t>(src, 8);
    wr<uint32_t>(self, 0x80, z);
    return z;
}

} // namespace h2::impl
