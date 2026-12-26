// ZAllocMany::vf196 -- 0x00461030 -- vf32(this->0x6E, a): the dword at this+0x6E (unaligned) and the argument, result passed through.
//
//   uint32_t __thiscall ZAllocMany_vf196(ZAllocMany* this, uint32_t a);                                // RET 4; whatever vf32 returns (EAX, and ST0) is left untouched
//
// return this.vf32(this->0x6E, a);
// Verified in the function lab (tests/lab/ZAllocMany_vf196.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZAllocMany_vf196(void* self, void* /*edx*/, uint32_t a) {
    return h2::vcall<uint32_t>(self, 32, rd<uint32_t>(self, 0x6E), a);
}

} // namespace h2::impl
