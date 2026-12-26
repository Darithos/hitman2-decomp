// ZPlayer::vf349 -- 0x0045F3D0 -- call vf348(a1, a2), then copy the three dwords at this+0x585 / +0x589 / +0x58D (unaligned) to `out`.
//
//   void* __thiscall ZPlayer_vf349(ZPlayer* this, uint32_t a1, uint32_t a2, void* out);                // RET 0xC; returns `out` (the last stack argument) in EAX -- callers use it
//
// this.vf348(a1, a2);  out[0] = this->0x585;  out[1] = this->0x589;  out[2] = this->0x58D;           // read / write interleaved, like the original
// Verified in the function lab (tests/lab/ZPlayer_vf349.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZPlayer_vf349(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, void* out) {
    h2::vcall<void>(self, 348, a1, a2);
    wr<uint32_t>(out, 0x0, rd<uint32_t>(self, 0x585));
    wr<uint32_t>(out, 0x4, rd<uint32_t>(self, 0x589));
    wr<uint32_t>(out, 0x8, rd<uint32_t>(self, 0x58D));
    return out;
}

} // namespace h2::impl
