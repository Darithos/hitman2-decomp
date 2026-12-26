// FUN_0050aa70 -- 0x0050AA70 -- clear flag bit 4 of the byte at this+0x7A4 and zero the dword at this+0x75A. Referenced from 0x0057143C (a call inside code Ghidra has no function for).
//
//   uint32_t __thiscall FUN_0050aa70(void* this);          // plain RET, no stack argument; EAX = (callerEAX & 0xFFFFFF00) | the byte read from this+0x7A4 and masked with 0xEF
//
//   al = *(uint8_t*)(this + 0x7A4) & 0xEF;                 // mov al,[ecx+0x7A4] ; and al,0xEF   (only AL is written: EAX bits 8..31 are the caller's)
//   *(uint32_t*)(this + 0x75A) = 0;                        // unaligned dword store, between the byte read and the byte write
//   *(uint8_t*)(this + 0x7A4) = al;
//
// EAX: AL only, so `entryEax` (the hook stub copies the caller's EAX into EDX; EDX is not an input here) supplies bits 8..31.
// Verified in the function lab (tests/lab/FUN_0050aa70.cpp, original entered through lab::EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0050aa70(void* self, uint32_t entryEax) {
    const uint32_t al = static_cast<uint32_t>(h2::rd<uint8_t>(self, 0x7A4)) & 0xEFu;
    h2::wr<uint32_t>(self, 0x75A, 0u);
    h2::wr<uint8_t>(self, 0x7A4, static_cast<uint8_t>(al));
    return (entryEax & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
