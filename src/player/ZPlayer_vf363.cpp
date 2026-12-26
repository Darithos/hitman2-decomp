// ZPlayer vtable slot 363 -- 0x0045C320 -- fill a result record from the object pointed to by out->+0x00 (a "speed" ratio and its inputs).
//
//   void* __thiscall ZPlayer_vf363(ZPlayer* this, uint8_t* out);            // RET 4; returns `out` (arg1) in EAX on both paths -- callers use it
//
// out layout (6 dwords): +0x00 object pointer (input), +0x04 float result, +0x08 int32 d, +0x0C/+0x10/+0x14 raw copies of obj+0x70/+0x74/+0x78.
// obj == null: +0x04..+0x14 are zeroed. Otherwise
//     out[+0x0C..+0x14] = obj[+0x70..+0x78]            (three raw dwords, copied BEFORE d is read, so an overlapping obj behaves as in the original)
//     d = (int32)obj[+0x64] - (int32)obj[+0x60]        out[+0x08] = d
//     out[+0x04] = sqrt(x*x + z*z) / (d * 2.4f)        x = (float)out[+0x0C], z = (float)out[+0x14]; x87 extended arithmetic, rounded to float on the store
// (2.4f is the float constant at 0x00646EB0). No guard for d == 0 (the division yields +-Inf / NaN, as in the original).
//
// Verified in the function lab (tests/lab/ZPlayer_vf363.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZPlayer_vf363(void* /*self*/, void* /*edx*/, void* out) {
    void* obj = rdp(out, 0x00);
    if (!obj) {
        for (uintptr_t off = 0x04; off <= 0x14; off += 4) wr<uint32_t>(out, off, 0);
        return out;
    }
    wr<uint32_t>(out, 0x0C, rd<uint32_t>(obj, 0x70));
    wr<uint32_t>(out, 0x10, rd<uint32_t>(obj, 0x74));
    wr<uint32_t>(out, 0x14, rd<uint32_t>(obj, 0x78));
    const int32_t d = static_cast<int32_t>(rd<uint32_t>(obj, 0x64) - rd<uint32_t>(obj, 0x60));
    wr<int32_t>(out, 0x08, d);
    const double x = rd<float>(out, 0x0C);
    const double z = rd<float>(out, 0x14);
    const float k = 2.4f;
    wr<float>(out, 0x04, static_cast<float>(std::sqrt(z * z + x * x) / (static_cast<double>(d) * k)));
    return out;
}

} // namespace h2::impl
