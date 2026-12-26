// FUN_004131f0 -- 0x004131F0 (vtable slot 28 of the class at 0x0063BD00) -- setter: `this[0x7F] = a` (unaligned dword); returns a.
//
//   uint32_t __thiscall FUN_004131f0(void* this, uint32_t a);  // RET 4; EAX = a (`mov eax,[esp+4]`)
//
// Verified in the function lab (tests/lab/FUN_004131f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004131f0(void* self, void* /*edx*/, uint32_t a) {
    h2::wr<uint32_t>(self, 0x7F, a);
    return a;
}

} // namespace h2::impl
