// ZPlayer::vf348 -- 0x0045F360 -- call vf33(a1, b), then b += (float)this->0x59D * (float3 at a1 + 0xC).
//
//   uint32_t __thiscall ZPlayer_vf348(ZPlayer* this, const void* a1, float* b);                        // RET 8; EAX = the result of the vf33 call
//
// this.vf33(a1, b);  f = this->0x59D (raw dword used as a float, unaligned);  b[k] = float(double(P[k]) * f + double(b[k])) for P = a1 + 0xC;
// (all six reads happen before the three stores, so overlapping a1 / b behave like the original). Verified in the function lab (tests/lab/ZPlayer_vf348.cpp).
// Not hooked into the game.
//
// EAX AT THE RET (2026-10-11; it was `void`, the original leaves a value that callers may read): the last call is vf33 and everything after it is x87 code and POPs, none of which writes
// EAX, so EAX = the full result of vf33 (0x0043D140 -> 0x005BD0E0 for ZPlayer, which writes EAX itself from its first instruction on, i.e. its result does not depend on the EAX
// at its entry; a plain C++ call reads it faithfully).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf348(void* self, void* /*edx*/, const void* a1, void* b) {
    const uint32_t result = h2::vcall<uint32_t>(self, 33, a1, b);
    const double f = static_cast<double>(rd<float>(self, 0x59D));
    const uint8_t* const p = static_cast<const uint8_t*>(a1) + 0xC;
    double r[3];
    for (unsigned k = 0; k < 3; ++k) r[k] = static_cast<double>(rd<float>(p, 4u * k)) * f + static_cast<double>(rd<float>(b, 4u * k));
    for (unsigned k = 0; k < 3; ++k) wr<float>(b, 4u * k, static_cast<float>(r[k]));
    return result;                                    // the x87 code and the POPs do not write EAX
}

} // namespace h2::impl
