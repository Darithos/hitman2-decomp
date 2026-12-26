// FUN_0048a670 -- 0x0048A670 -- store a 16-bit value at this+0x76 (vtable slot, data reference 0x0064B868 only).
//
//   uint32_t __thiscall FUN_0048a670(void* this, uint32_t a1);      // RET 4; EAX = (entry EAX & 0xFFFF0000) | (a1 & 0xFFFF)
//
//   mov ax,[esp+4] ; mov [ecx+0x76],ax ; ret 4          (16-bit load and store; only AX is written, bits 16..31 of EAX stay as they were on entry)
// EAX (R1): `entryEax` (second parameter) supplies the upper half. The argument is read as a WORD: the upper half of a1 is ignored.
// Verified in the function lab (tests/lab/FUN_0048a670.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0048a670(void* self, uint32_t entryEax, uint32_t a1) {
    const uint16_t v = (uint16_t)(a1 & 0xFFFFu);
    h2::wr<uint16_t>(self, 0x76, v);
    return (entryEax & 0xFFFF0000u) | v;
}

} // namespace h2::impl
