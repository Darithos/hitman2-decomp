// ZPlayer vtable slot 372 -- 0x0045B860 -- fill a 3-float vector with (1.0, 1.0, 1.0).
//
//   void* __thiscall ZPlayer_vf372(ZPlayer* this, uint32_t out[3]);          // RET 4; EAX = out (the original keeps the pointer in EAX: MOV EAX,[ESP+4] ... RET 4)
//
// `this` is not used. It was `void` until 2026-10-11; the original returns its output pointer and callers may use it. Verified in the function lab (tests/lab/ZPlayer_vf372.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZPlayer_vf372(void* /*self*/, void* /*edx*/, void* out) {
    wr<uint32_t>(out, 0x0, 0x3F800000);
    wr<uint32_t>(out, 0x4, 0x3F800000);
    wr<uint32_t>(out, 0x8, 0x3F800000);
    return out;
}

} // namespace h2::impl
