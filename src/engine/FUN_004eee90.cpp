// FUN_004eee90 -- 0x004EEE90 -- (hm2nightvisioncamera.cpp) store the float constant 0x444D0000 (820.0) at this+0x193 (unaligned dword).
//
//   uint32_t __thiscall FUN_004eee90(void* this /*, EDX = entryEax*/);    // plain RET, no stack argument (ECX read); EAX never written = the caller's EAX
//
//   [this+0x193] = 0x444D0000 ;  return;
//
// EAX: this function never writes EAX, so the caller's EAX comes back unchanged: `entryEax` (the hook stub copies the caller's EAX into EDX). The second parameter is spelled exactly entryEax.
// Vtable-only function. Verified in the function lab (tests/lab/FUN_004eee90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004eee90(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x193, 0x444D0000u);
    return entryEax;
}

} // namespace h2::impl
