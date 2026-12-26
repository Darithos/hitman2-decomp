// ZMoveOnSpline::vf186 -- 0x00593030 -- reset the spline state and apply a clamped value: p is clamped to [0.0 (0x0063B7F0), 1.0 (0x0063B7E8)].
//
//   uint32_t __thiscall ZMoveOnSpline_vf186(ZMoveOnSpline* this, uint32_t pBits);                      // RET 4; the float argument is taken as raw bits; RETURNS the EAX of this.vf12() (callers use it)
//
// if (this->0x16B && this->0x16F) this->0x16F.vf127(1);                                              // both fields are unaligned dwords
// this->0x173 = -1.0f;  this->0x16B = 0;
// l = pBits;  if (p < K1) l = 0;  else if (p > K2) l = 0x3F800000;                                   // NaN passes through unchanged (bits kept)
// this.vf173(l);  r = this.vf12();  this->0xC8 = 1;  return r;                                       // the original leaves vf12's EAX untouched (the store to 0xC8 does not use EAX)
// K1 / K2 are the floats at 0x0063B7F0 / 0x0063B7E8. Verified in the function lab (tests/lab/ZMoveOnSpline_vf186.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMoveOnSpline_vf186(void* self, void* /*edx*/, uint32_t pBits) {
    if (rd<uint32_t>(self, 0x16B) != 0) {
        void* const obj = rdp(self, 0x16F);
        if (obj != nullptr) h2::vcall<void>(obj, 127, 1u);
    }
    float p;
    memcpy(&p, &pBits, 4);
    const float lo = rd<float>(reinterpret_cast<const void*>(static_cast<uintptr_t>(0x0063B7F0u)), 0);
    const float hi = rd<float>(reinterpret_cast<const void*>(static_cast<uintptr_t>(0x0063B7E8u)), 0);
    wr<uint32_t>(self, 0x173, 0xBF800000u);
    wr<uint32_t>(self, 0x16B, 0);
    uint32_t l = pBits;
    if (p < lo) l = 0;
    else if (p > hi) l = 0x3F800000u;
    h2::vcall<void>(self, 173, l);
    const uint32_t r = h2::vcall<uint32_t>(self, 12);
    wr<uint32_t>(self, 0xC8, 1);
    return r;
}

} // namespace h2::impl
