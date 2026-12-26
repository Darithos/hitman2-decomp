// FUN_00462ce0 -- 0x00462CE0 -- clear a 3-dword vector: this[0..2] = 0. Callers: FUN_00462a30 (0x00462AAC, 0x00462BB4), FUN_00462d30 (0x00462DAC, 0x00462EB4): `lea ecx,[ebp-..] ; call`.
//
//   uint32_t __thiscall FUN_00462ce0(void* this);          // plain RET, no stack argument; EAX = 0 (`xor eax,eax`, all of EAX)
//
//   [this+8] = 0;  [this+4] = 0;  [this+0] = 0;  return 0;      // stored in this order
// Verified in the function lab (tests/lab/FUN_00462ce0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00462ce0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 8, 0u);
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 0, 0u);
    return 0u;
}

} // namespace h2::impl
