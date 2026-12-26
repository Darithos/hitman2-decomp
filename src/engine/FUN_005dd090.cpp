// FUN_005dd090 -- 0x005DD090 -- address of the entry `n` below the top of a script-VM value stack (the stack is an array of 8-byte entries: this+0 = array base, this+8 = entry count).
//
//   void* __thiscall FUN_005dd090(void* this, uint32_t n);     // RET 4 (callers 0x005D9CDA, 0x005D9D1F ...: `push edi ; call`, ECX = this+0x2A)
//
//   return [this] + ([this+8] - n)*8 - 8 ;                      // EAX = the entry pointer, all of EAX (32-bit wrap-around arithmetic); nothing is written
// Verified in the function lab (tests/lab/FUN_005dd090.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005dd090(void* self, void* /*edx*/, uint32_t n) {
    const uint32_t count = h2::rd<uint32_t>(self, 8);
    const uint32_t base = h2::rd<uint32_t>(self, 0);
    return base + (count - n) * 8u - 8u;
}

} // namespace h2::impl
