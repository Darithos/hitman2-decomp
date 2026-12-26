// ZPlayer vtable slot 376 -- 0x0045C6E0 -- copy the three dwords at +0x585, +0x589, +0x58D (a 3-vector) into the caller's buffer.
//
//   void* __thiscall ZPlayer_vf376(ZPlayer* this, uint32_t out[3]);          // RET 4; EAX = out (the original keeps the pointer in EAX: MOV EAX,[ESP+4] ... RET 4)
//
// It was `void` until 2026-10-11; the original returns its output pointer and callers may use it. Verified in the function lab (tests/lab/ZPlayer_vf376.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZPlayer_vf376(void* self, void* /*edx*/, void* out) {
    wr<uint32_t>(out, 0x0, rd<uint32_t>(self, 0x585));
    wr<uint32_t>(out, 0x4, rd<uint32_t>(self, 0x589));
    wr<uint32_t>(out, 0x8, rd<uint32_t>(self, 0x58D));
    return out;
}

} // namespace h2::impl
