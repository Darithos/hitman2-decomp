// ZCAMERA vtable slot 152 -- 0x00430820 -- scale a 3-float input into a 2-float output through the camera's scale factors.
//
//   void* __thiscall ZCAMERA_vf152(ZCAMERA* this, float* dst, const float* src);   // RET 8; EAX = src when bit 0 of the byte at +0x44 is set, else dst
//
// Bit 0 of the byte at +0x44 set:   dst[0] = this->+0x38 * src[0];  dst[1] = -(this->+0x3C * src[1]).
// Clear:   z = src[2], raised to 0.001 (the float at 0x0064084C) when it is smaller (NaN is kept);  f = this->+0x54 / z;
//          dst[0] = f * src[0];  dst[1] = -((this->+0x3C * src[1]) * f).
// x87 arithmetic at extended precision, rounded to float on the stores; dst[0] is stored before src[1] is read (aliasing).
// EAX at the ret (callers use it): bit 0 set -> EAX = src (the `mov eax,[esp+8]` that addresses the FMUL operand is left in place);
// bit 0 clear -> EAX = dst (`mov eax,[esp+4]`, after FNSTSW AX has used the register). Both are the unchanged stack arguments (pointer values).
// Verified in the function lab (tests/lab/ZCAMERA_vf152.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZCAMERA_vf152(void* self, void* /*edx*/, void* dst, const void* src) {
    if (rd<uint8_t>(self, 0x44) & 1) {
        wr<float>(dst, 0x0, static_cast<float>(static_cast<double>(rd<float>(self, 0x38)) * rd<float>(src, 0x0)));
        wr<float>(dst, 0x4, static_cast<float>(-(static_cast<double>(rd<float>(self, 0x3C)) * rd<float>(src, 0x4))));
        return const_cast<void*>(src);                                 // EAX = src (arg2)
    } else {
        double z = rd<float>(src, 0x8);
        const float kMinDepth = 0.001f;
        if (z < kMinDepth) z = kMinDepth;
        const double f = static_cast<double>(rd<float>(self, 0x54)) / z;
        wr<float>(dst, 0x0, static_cast<float>(f * rd<float>(src, 0x0)));
        wr<float>(dst, 0x4, static_cast<float>(-((static_cast<double>(rd<float>(self, 0x3C)) * rd<float>(src, 0x4)) * f)));
        return dst;                                                    // EAX = dst (arg1)
    }
}

} // namespace h2::impl
