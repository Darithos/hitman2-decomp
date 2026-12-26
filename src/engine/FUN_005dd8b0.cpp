// FUN_005dd8b0 -- 0x005DD8B0 -- store a dword (a float's bits) at this+6 of a script value (an unaligned field: the header is packed).
//
//   uint32_t __thiscall FUN_005dd8b0(void* this, uint32_t bits);  // RET 4 (callers 0x005DA7FF, 0x005DA888: `fstp dword ptr [esp] ; call`: the argument is a float pushed as its 4 bytes; copied raw, no FLD)
//
//   [this+6] = bits ;  return bits ;                              // `mov eax,[esp+4]` stays in EAX: all of EAX = the argument
// Verified in the function lab (tests/lab/FUN_005dd8b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd8b0(void* self, void* /*edx*/, uint32_t bits) {
    h2::wr<uint32_t>(self, 6, bits);
    return bits;
}

} // namespace h2::impl
