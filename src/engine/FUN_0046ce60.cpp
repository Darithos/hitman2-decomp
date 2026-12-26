// FUN_0046ce60 -- 0x0046CE60 -- a stream/buffer getter: the distance between the dwords at this+4 and this+8 (a size in bytes: [this+8] - [this+4]).
//
//   uint32_t __thiscall FUN_0046ce60(void* this);     // plain RET, no stack argument; referenced only by vtable slots (0x0066112C, 0x006611AC, 0x00648134): no direct caller
//
//   return [this+8] - [this+4];                        // `mov eax,[ecx+8] ; sub eax,[ecx+4] ; ret` : EAX written in full
//
// Verified in the function lab (tests/lab/FUN_0046ce60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046ce60(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 8) - h2::rd<uint32_t>(self, 4);
}

} // namespace h2::impl
