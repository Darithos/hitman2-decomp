// ZPlayer vtable slot 152 -- 0x0045D7A0 -- copy three raw dwords (+0xB12, +0xB16, +0xB1A) to the caller's buffer and return the float at +0xB1E,
// except that a value below 2^-13 (the float at 0x0063B628 is 0.0001220703125) is replaced by 0.0 (the float at 0x0063B7F0).
//
//   float __thiscall ZPlayer_vf152(ZPlayer* this, uint32_t out[3]);          // RET 4, result in ST0
//
// A NaN is not "less than": it is returned as it is. The three copies come first (read, write, read, write, ...), so an output buffer that
// overlaps the object is handled as in the original. Verified in the function lab (tests/lab/ZPlayer_vf152.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

float __fastcall ZPlayer_vf152(void* self, void* /*edx*/, void* out) {
    wr<uint32_t>(out, 0x0, rd<uint32_t>(self, 0xB12));
    wr<uint32_t>(out, 0x4, rd<uint32_t>(self, 0xB16));
    wr<uint32_t>(out, 0x8, rd<uint32_t>(self, 0xB1A));
    const float v = rd<float>(self, 0xB1E);
    if (v < 0.0001220703125f) return 0.0f;
    return v;
}

} // namespace h2::impl
