// ZBoid vtable slot 211 -- 0x004F63A0 -- reset the boid's effect-slot state.
//
//   uint32_t __thiscall ZBoid_vf211(ZBoid* this);                            // RET; EAX = 0 (the original's `xor eax,eax` zero is left in EAX; callers use it)
//
// Dwords set to 0: +0x261, +0x1DD, +0x1E9, +0x201, +0x209, +0x20D, +0x269, +0x27D, +0x281, +0x221, +0x211, +0x241, +0x1C9, +0x1CD (in this order);
// +0x1A7, +0x1AB, +0x1AF = 1.0f; +0x1B3, +0x1B7, +0x1BB = 0; byte +0x1BF = 0. Returns 0. Verified in the function lab (tests/lab/ZBoid_vf211.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoid_vf211(void* self, void* /*edx*/) {
    static const uintptr_t zeros[] = {0x261, 0x1DD, 0x1E9, 0x201, 0x209, 0x20D, 0x269, 0x27D, 0x281, 0x221, 0x211, 0x241, 0x1C9, 0x1CD};
    for (uintptr_t off : zeros) wr<uint32_t>(self, off, 0);
    wr<uint32_t>(self, 0x1A7, 0x3F800000u);
    wr<uint32_t>(self, 0x1AB, 0x3F800000u);
    wr<uint32_t>(self, 0x1AF, 0x3F800000u);
    wr<uint32_t>(self, 0x1B3, 0);
    wr<uint32_t>(self, 0x1B7, 0);
    wr<uint32_t>(self, 0x1BB, 0);
    wr<uint8_t>(self, 0x1BF, 0);
    return 0;
}

} // namespace h2::impl
