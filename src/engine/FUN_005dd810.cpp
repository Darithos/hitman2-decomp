// FUN_005dd810 -- 0x005DD810 -- set the type code (low nibble) of a script value header: the word at this+6 keeps its upper 12 bits and gets (argument & 0xF) in the low 4.
//
//   uint32_t __thiscall FUN_005dd810(void* this, uint32_t type);   // RET 4 (callers 0x005DA7C2 `push 2`, 0x005DA7D0 `push 3`, 0x005DA8A2 ... ; only the low byte of the argument is read)
//
//   w = [this+6 (word)] ; [this+6 (word)] = (type & 0xF) | (w & 0xFFF0) ;
//   return w & 0xFFF0 ;                                           // EAX at the RET: `xor eax,eax ; mov ax,[ecx+6] ; and eax,0xFFF0` -- the OLD word with the low nibble cleared, all of EAX
// Verified in the function lab (tests/lab/FUN_005dd810.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd810(void* self, void* /*edx*/, uint32_t type) {
    const uint32_t lo = static_cast<uint32_t>(static_cast<uint8_t>(type)) & 0xFu;
    const uint32_t hi = static_cast<uint32_t>(h2::rd<uint16_t>(self, 6)) & 0xFFF0u;
    h2::wr<uint16_t>(self, 6, static_cast<uint16_t>(lo | hi));
    return hi;
}

} // namespace h2::impl
