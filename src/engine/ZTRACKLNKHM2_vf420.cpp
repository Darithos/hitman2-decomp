// ZTRACKLNKHM2 vtable slot 420 -- 0x00509700 -- set bit 0 of the byte at +0x7A4 to bit 0 of the (byte) argument; the other bits are kept.
//
//   uint32_t __thiscall ZTRACKLNKHM2_vf420(ZTRACKLNKHM2* this, uint8_t flag);    // RET 4; EAX = (caller's EAX & 0xFFFFFF00) | the OLD value of the byte at +0x7A4
//
// (It was `void` until 2026-10-11. The original starts with MOV AL,[ECX+0x7A4] and never touches EAX again (the rest works in DL / BL, EBX is saved and restored): AL is
// the byte as it was BEFORE the update and bits 8..31 of EAX are the CALLER's EAX unchanged. The second parameter is therefore `uint32_t entryEax` (the hook stub copies the
// caller's EAX into EDX for such functions) and the result is built like the original does.)
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf420.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTRACKLNKHM2_vf420(void* self, uint32_t entryEax, uint32_t flag) {
    const uint8_t old = rd<uint8_t>(self, 0x7A4);
    wr<uint8_t>(self, 0x7A4, static_cast<uint8_t>(((old ^ flag) & 1) ^ old));
    return (entryEax & 0xFFFFFF00u) | old;                          // MOV AL,[ECX+0x7A4] only writes AL
}

} // namespace h2::impl
