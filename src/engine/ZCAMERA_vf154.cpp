// ZCAMERA vtable slot 154 -- 0x004308D0 -- project a 2D point through the camera: in place (orthographic) or into a separate output (perspective).
//
//   void* __thiscall ZCAMERA_vf154(ZCAMERA* this, float* io, float* out);    // RET 8; RETURNS `out` (orthographic) / `io` (perspective): callers read EAX
//
// Bit 0 of the byte at +0x44 set:   io[2] = 0; io[0] /= this->+0x38; io[1] /= this->+0x3C (both computed before either store); then, if out != null:
//                                   out[2] = 1.0f, out[0] = 0, out[1] = 0 (in that order).
// Clear:   k = 1.0 / this->+0x54;  out[2] = 1.0f; out[0] = k * io[0]; out[1] = (k / this->+0x3C) * io[1] (out is NOT checked for null here);
//          then io[2] = 0, io[0] = 0, io[1] = 0. x87 precision, rounded to float on the stores.
//
// EAX AT THE RET: the original loads `io` (arg1) into EAX at the start and never changes it on the perspective path: EAX = io. On the orthographic path
// it reloads EAX with `out` (arg2, at +8) before the null check, and both the null and the non-null exits keep it: EAX = out (0 when out is null).
// Verified in the function lab (tests/lab/ZCAMERA_vf154.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZCAMERA_vf154(void* self, void* /*edx*/, void* io, void* out) {
    if (rd<uint8_t>(self, 0x44) & 1) {
        const double y = static_cast<double>(rd<float>(io, 0x4)) / rd<float>(self, 0x3C);
        const double x = static_cast<double>(rd<float>(io, 0x0)) / rd<float>(self, 0x38);
        wr<uint32_t>(io, 0x8, 0);
        wr<float>(io, 0x0, static_cast<float>(x));
        wr<float>(io, 0x4, static_cast<float>(y));
        if (out) {
            wr<uint32_t>(out, 0x8, 0x3F800000u);
            wr<uint32_t>(out, 0x0, 0);
            wr<uint32_t>(out, 0x4, 0);
        }
        return out;
    } else {
        const double k = 1.0 / rd<float>(self, 0x54);
        const double k3 = k / rd<float>(self, 0x3C);
        const double y = k3 * rd<float>(io, 0x4);
        const double x = k * rd<float>(io, 0x0);
        wr<uint32_t>(out, 0x8, 0x3F800000u);
        wr<float>(out, 0x0, static_cast<float>(x));
        wr<float>(out, 0x4, static_cast<float>(y));
        wr<uint32_t>(io, 0x8, 0);
        wr<uint32_t>(io, 0x0, 0);
        wr<uint32_t>(io, 0x4, 0);
        return io;
    }
}

} // namespace h2::impl
