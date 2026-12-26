// FUN_005c2be0 -- 0x005C2BE0 -- reset a 9-float matrix block (+0x00..+0x1F) plus +0x20 to the identity pattern: 3x3 rows at +0/+0xC/+0x18 and the dwords +0x1C/+0x20 zeroed.
//
//   uint32_t __thiscall FUN_005c2be0(void* this);             // plain RET, no stack argument (callers: FindFaces, DrawIt, FUN_00431190 ... `lea/mov ecx,..; call`); EAX = 0 (full: `xor eax,eax` is never overwritten)
//
//   [+0x1C] = 0 ; [+0x20] = 0 ; [+0x18] = 1.0f ; [+0x0C] = 0 ; [+0x10] = 1.0f ; [+0x14] = 0 ; [+0x00] = 0 ; [+0x04] = 0 ; [+0x08] = 1.0f
//   (in that order; EDX is used as the 1.0f temporary, EAX stays 0 and is the return value)
//
// Verified in the function lab (tests/lab/FUN_005c2be0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005c2be0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint32_t>(self, 0x20, 0u);
    h2::wr<uint32_t>(self, 0x18, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint32_t>(self, 0x10, 0x3F800000u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x00, 0u);
    h2::wr<uint32_t>(self, 0x04, 0u);
    h2::wr<uint32_t>(self, 0x08, 0x3F800000u);
    return 0u;
}

} // namespace h2::impl
