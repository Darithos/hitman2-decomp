// ZCAMERA vtable slot 153 -- 0x00430880 -- map a 2D point through the camera's scale factors.
//
//   void* __thiscall ZCAMERA_vf153(ZCAMERA* this, float* dst, const float* src);   // RET 8; RETURNS (EAX): src in the orthographic path, dst in the perspective path
//
// If bit 0 of the byte at +0x44 is set (orthographic):  dst[0] = src[0] / this->+0x38;  dst[1] = -(src[1] / this->+0x3C).
// Otherwise (perspective), with dst[2] as an INPUT (the depth):  t = 1.0 / (this->+0x54 / dst[2]);  dst[0] = t * src[0];  dst[1] = -((t / this->+0x3C) * src[1]).
// All arithmetic is done at x87 (extended) precision and rounded to float on the stores; dst[0] is stored before src[1] is read (aliasing).
// 1.0 is the float constant at 0x0063B7E8. The original leaves a pointer argument in EAX (callers use it): the orthographic path ends with EAX = src (arg2,
// loaded at 0x00430886), the perspective path with EAX = dst (arg1, loaded at 0x004308A6); the x87 code never touches EAX.
// Verified in the function lab (tests/lab/ZCAMERA_vf153.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZCAMERA_vf153(void* self, void* /*edx*/, void* dst, const void* src) {
    if (rd<uint8_t>(self, 0x44) & 1) {
        wr<float>(dst, 0x0, static_cast<float>(static_cast<double>(rd<float>(src, 0x0)) / rd<float>(self, 0x38)));
        wr<float>(dst, 0x4, static_cast<float>(-(static_cast<double>(rd<float>(src, 0x4)) / rd<float>(self, 0x3C))));
        return const_cast<void*>(src);
    } else {
        const double t = 1.0 / (static_cast<double>(rd<float>(self, 0x54)) / rd<float>(dst, 0x8));
        wr<float>(dst, 0x0, static_cast<float>(t * rd<float>(src, 0x0)));
        wr<float>(dst, 0x4, static_cast<float>(-((t / rd<float>(self, 0x3C)) * rd<float>(src, 0x4))));
        return dst;
    }
}

} // namespace h2::impl
