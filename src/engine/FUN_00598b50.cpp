// FUN_00598b50 -- 0x00598B50 -- (movealongpath.cpp) byte setter that returns the old value: swap the byte at this+0x10 with the low byte of the argument.
//
//   uint32_t __thiscall FUN_00598b50(void* this, uint32_t value);    // RET 4; EAX = (caller's EAX & 0xFFFFFF00) | old byte
//
//   dl = byte [esp+4];  al = byte [this+0x10];  byte [this+0x10] = dl;  ret 4
//
// EAX AT THE RET: only AL is written (`mov al,[ecx+0x10]`), bits 8..31 are the CALLER's: second parameter `entryEax` (the hook stub copies the caller's EAX into EDX). EDX is
// clobbered by the original (dead). Only the low byte of the pushed argument is read.
// Verified in the function lab (tests/lab/FUN_00598b50.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00598b50(void* self, uint32_t entryEax, uint32_t value) {
    const uint8_t old = h2::rd<uint8_t>(self, 0x10);
    h2::wr<uint8_t>(self, 0x10, static_cast<uint8_t>(value));
    return (entryEax & 0xFFFFFF00u) | old;
}

} // namespace h2::impl
