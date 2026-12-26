// ZLNKOBJ vtable slot 152 -- 0x0047E2D0 -- zero a 3-dword vector and return 0.0f (the float constant at 0x0063B7F0 is 0.0).
//
//   float __thiscall ZLNKOBJ_vf152(ZLNKOBJ* this, uint32_t out[3]);          // RET 4, result in ST0
//
// `this` is not used. Verified in the function lab (tests/lab/ZLNKOBJ_vf152.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

float __fastcall ZLNKOBJ_vf152(void* /*self*/, void* /*edx*/, void* out) {
    wr<uint32_t>(out, 0x0, 0);
    wr<uint32_t>(out, 0x4, 0);
    wr<uint32_t>(out, 0x8, 0);
    return 0.0f;
}

} // namespace h2::impl
