// CMAINCAMERACONTROL_GetBaseViewport -- 0x004C7260 -- copy this+0x78 / +0x7C / +0x80 (3 dwords) into the buffer `dst`.
//
//   void* __thiscall CMAINCAMERACONTROL_GetBaseViewport(void* this, void* dst);   // RET 4; EAX = dst (`mov eax,[esp+4]`, never overwritten; all of EAX)
//
// Plain integer loads/stores in the order +0, +4, +8. Verified in the function lab (tests/lab/CMAINCAMERACONTROL_GetBaseViewport.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

void* __fastcall CMAINCAMERACONTROL_GetBaseViewport(void* self, void* /*edx*/, void* dst) {
    wr<uint32_t>(dst, 0, rd<uint32_t>(self, 0x78));
    wr<uint32_t>(dst, 4, rd<uint32_t>(self, 0x7C));
    wr<uint32_t>(dst, 8, rd<uint32_t>(self, 0x80));
    return dst;
}

} // namespace h2::impl
