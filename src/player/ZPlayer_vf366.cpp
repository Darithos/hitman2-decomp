// ZPlayer::vf366 -- 0x0045F2D0 -- L = b + (-this->0x59D) * (float3 at a1 + 0xC), then hand (a1, &L) to vf32 of the object vf9 returns.
//
//   uint32_t __thiscall ZPlayer_vf366(ZPlayer* this, const void* a1, const float* b);                  // RET 8; returns the EAX of the vf32 call (callers use it)
//
// f = -(float)this->0x59D (unaligned);  L[k] = float(double(P[k]) * f + double(b[k])) for P = a1 + 0xC;  this.vf9().vf32(a1, &L);
// (`L` is a 12-byte local of the original; only its address is passed.) Verified in the function lab (tests/lab/ZPlayer_vf366.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf366(void* self, void* /*edx*/, const void* a1, const void* b) {
    const double f = static_cast<double>(-rd<float>(self, 0x59D));
    const uint8_t* const p = static_cast<const uint8_t*>(a1) + 0xC;
    float local[3];
    for (unsigned k = 0; k < 3; ++k) local[k] = static_cast<float>(static_cast<double>(rd<float>(p, 4u * k)) * f + static_cast<double>(rd<float>(b, 4u * k)));
    void* const obj = h2::vcall<void*>(self, 9);
    return h2::vcall<uint32_t>(obj, 32, a1, &local[0]);
}

} // namespace h2::impl
