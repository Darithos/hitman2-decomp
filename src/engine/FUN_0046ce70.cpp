// FUN_0046ce70 -- 0x0046CE70 -- a stream/buffer getter: the distance between the dwords at this+8 and this+0xC (a size in bytes: [this+0xC] - [this+8]).
//
//   uint32_t __thiscall FUN_0046ce70(void* this);     // plain RET, no stack argument; referenced only by vtable slots (0x00661130, 0x006611B0, 0x00648138): no direct caller
//
//   return [this+0xC] - [this+8];                      // `mov eax,[ecx+0xC] ; sub eax,[ecx+8] ; ret` : EAX written in full
//
// Verified in the function lab (tests/lab/FUN_0046ce70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046ce70(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0xC) - h2::rd<uint32_t>(self, 8);
}

} // namespace h2::impl
