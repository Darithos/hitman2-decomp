// ZCAMERA vtable slot 137 -- 0x00430BE0 -- copy the four dwords at this->+0x16D, +0x171, +0x175, +0x179 into the caller's buffer.
//
//   void* __thiscall ZCAMERA_vf137(ZCAMERA* this, uint32_t out[4]);          // RET 4; RETURNS out (EAX = the argument, loaded at 0x00430BE6; callers use it)
//
// Read, write, read, write ... in that order. Verified in the function lab (tests/lab/ZCAMERA_vf137.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZCAMERA_vf137(void* self, void* /*edx*/, void* out) {
    wr<uint32_t>(out, 0x0, rd<uint32_t>(self, 0x16D));
    wr<uint32_t>(out, 0x4, rd<uint32_t>(self, 0x171));
    wr<uint32_t>(out, 0x8, rd<uint32_t>(self, 0x175));
    wr<uint32_t>(out, 0xC, rd<uint32_t>(self, 0x179));
    return out;
}

} // namespace h2::impl
