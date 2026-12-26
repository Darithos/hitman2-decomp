// FUN_00462fe0 -- 0x00462FE0 -- store the argument in the (unaligned) dword at this+0x1AF. Callers: 0x0056710E and 0x0056711F (`push [esi] ; mov ecx,[edi+0x14] ; call`, then `pop edi ; pop esi ; ret 4`).
//
//   uint32_t __thiscall FUN_00462fe0(void* this, uint32_t a1);     // RET 4; EAX = a1 (`mov eax,[esp+4]` is kept: all of EAX)
//
//   [this+0x1AF] = a1;  return a1;
// Verified in the function lab (tests/lab/FUN_00462fe0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00462fe0(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 0x1AF, a1);
    return a1;
}

} // namespace h2::impl
