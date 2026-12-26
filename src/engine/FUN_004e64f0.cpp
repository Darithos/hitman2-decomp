// FUN_004e64f0 -- 0x004E64F0 -- (rigidbody.cpp) copy a 3-float vector (12 bytes at the argument) into this+0x13B..0x143, then run 0x004E5490 (InitParticles) on this.
//
//   uint32_t __thiscall FUN_004e64f0(void* this, const void* vec);        // RET 4; EAX = the result of 0x004E5490 (all of EAX)
//
//   [this+0x13B] = vec[0];  [this+0x13F] = vec[1];  [this+0x143] = vec[2];       // raw dwords, in this order (read, store, read, store, ...)
//   return 0x004E5490(this /*ECX*/);                   // __thiscall, no stack argument (RET 0, reads ECX), 1005 bytes; result left in EAX
//
// Callee-EAX: 0x004E5490 reaches `mov eax,[ecx]` (ECX = [esi+0x6E]) unconditionally before its first branch, so EAX is written on its only path: a plain call keeps the result.
// Verified in the function lab (tests/lab/FUN_004e64f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall FUN_004e64f0(void* self, void* /*edx*/, const void* vec) {
    wr<uint32_t>(self, 0x13B, rd<uint32_t>(vec, 0x0));
    wr<uint32_t>(self, 0x13F, rd<uint32_t>(vec, 0x4));
    wr<uint32_t>(self, 0x143, rd<uint32_t>(vec, 0x8));
    return h2::callThis<uint32_t>(0x004E5490, self);
}

} // namespace h2::impl
