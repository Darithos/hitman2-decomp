// ZSlider vtable slot 207 -- 0x004C3520 -- set the step count and its reciprocal: this->+0xAC = n, this->+0xB0 = 1.0 / (n - 1).
//
//   uint32_t __thiscall ZSlider_vf207(ZSlider* this, int32_t n);             // RET 4; RETURNS n - 1 (32-bit wrap; EAX = the decremented argument, callers use it)
//
// n - 1 wraps at 32 bits; the division is a float 1.0 (the float at 0x0063B7E8) divided at x87 precision by the int, rounded to float on the store;
// n == 1 gives +Inf. The original's EAX (loaded with n, then DEC) is untouched by the x87 code, so it returns n - 1.
// Verified in the function lab (tests/lab/ZSlider_vf207.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSlider_vf207(void* self, void* /*edx*/, int32_t n) {
    wr<int32_t>(self, 0xAC, n);
    const int32_t last = static_cast<int32_t>(static_cast<uint32_t>(n) - 1u);
    wr<float>(self, 0xB0, static_cast<float>(1.0 / static_cast<double>(last)));
    return static_cast<uint32_t>(last);
}

} // namespace h2::impl
