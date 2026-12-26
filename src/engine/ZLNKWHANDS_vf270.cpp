// ZLNKWHANDS_vf270 -- 0x00481500 -- setter: store the low byte of the stack argument at this+0x40E.
//
//   uint32_t __thiscall ZLNKWHANDS_vf270(void* this, uint32_t value);       // RET 4 (the stack slot is a full dword, only its low byte is read)
//
// EAX at the RET: mov al,[esp+4] ; mov [ecx+0x40E],al ; ret 4 -> only AL is defined (= low byte of the argument), bits 8..31 = the CALLER's EAX on entry.
// Hence `uint32_t entryEax` as second parameter and the result (entryEax & 0xFFFFFF00) | (value & 0xFF).
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf270.cpp): full EAX, ESP balance of RET 4, stored byte only. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf270(void* self, uint32_t entryEax, uint32_t value) {
    wr<uint8_t>(self, 0x40E, static_cast<uint8_t>(value));
    return (entryEax & 0xFFFFFF00u) | (value & 0xFFu);
}

} // namespace h2::impl
