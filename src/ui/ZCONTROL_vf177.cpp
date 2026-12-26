// ZCONTROL::vf177 -- 0x004BEEB0 -- return the byte at this+0x88 in AL.
//
//   uint32_t __thiscall ZCONTROL_vf177(ZCONTROL* this);                      // RET; only AL is defined (see below)
//
// EAX at the RET: the original is `mov al,byte ptr [ecx+0x88] ; ret` -- no xor/movzx before it, so only AL is written and bits 8..31 are the CALLER's EAX on
// entry: `(entryEax & 0xFFFFFF00) | byte`. Second parameter `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX). Nothing is written.
// Verified in the function lab (tests/lab/ZCONTROL_vf177.cpp) through lab::EaxThunk, all 32 bits of EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;

uint32_t __fastcall ZCONTROL_vf177(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | static_cast<uint32_t>(rd<uint8_t>(self, 0x88));
}

} // namespace h2::impl
