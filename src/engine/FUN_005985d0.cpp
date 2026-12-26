// FUN_005985d0 -- 0x005985D0 -- CMoveAlongPath helper (a1): this[0xC] = a1, then clear three fields.
//
//   uint32_t __thiscall FUN_005985d0(void* this, uint32_t a1);   // RET 4; EAX = 0 (`xor eax,eax`: the full EAX)
//
//   mov eax,[esp+4] ; mov [ecx+0xC],eax ; xor eax,eax ; mov [ecx+0x18],eax ; mov [ecx+0x1C],eax ; mov [ecx+0x14],eax ; ret 4
//
// Verified in the function lab (tests/lab/FUN_005985d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005985d0(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 0xc, a1);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x1c, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    return 0u;
}

} // namespace h2::impl
