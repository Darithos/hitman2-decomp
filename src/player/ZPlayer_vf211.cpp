// ZPlayer::vf211 -- 0x0045EBE0 -- copy the 12-byte vector at `p` with the middle float increased by this->0x59D, then call vf355 with it.
//
//   uint32_t __thiscall ZPlayer_vf211(ZPlayer* this, uint32_t a, const void* p);                      // RET 8; returns the EAX of the vf355 call (callers use it)
//
// local = { p[0] (raw dword), (float)(p.y + this->0x59D), p[2] (raw dword) };  this.vf355(a, &local);
// (this->0x59D is an unaligned float; `local` is a 12-byte local of the original, only its address is passed.)
// Verified in the function lab (tests/lab/ZPlayer_vf211.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf211(void* self, void* /*edx*/, uint32_t a, const void* p) {
    uint32_t local[3];
    local[0] = rd<uint32_t>(p, 0);
    const float y = static_cast<float>(static_cast<double>(rd<float>(p, 4)) + static_cast<double>(rd<float>(self, 0x59D)));
    wr<float>(&local[0], 4, y);
    local[2] = rd<uint32_t>(p, 8);
    return h2::vcall<uint32_t>(self, 355, a, &local[0]);
}

} // namespace h2::impl
