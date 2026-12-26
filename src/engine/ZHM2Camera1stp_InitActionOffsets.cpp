// ZHM2Camera1stp_InitActionOffsets -- 0x004EC1F0 -- (hm2camera1stp.cpp) store the first-person camera's 16 action-offset floats (this+0x165 .. this+0x19D, one dword each).
//
//   uint32_t __thiscall ZHM2Camera1stp_InitActionOffsets(void* this);      // plain RET, no stack argument; EAX = 0 (`xor eax,eax`, never written again)
//
// Dwords (offset -> value): 165=0x420C0000 169=0 16D=0 171=0x41F00000 175=0 179=0 17D=0 181=0xC25C0000 185=0 189=0 18D=0xC2C80000 191=0xC2480000 195=0 199=0xC1F00000 19D=0.
// Convention read from the asm only (ECX read first, plain RET, no stack argument); no direct caller (vtable slot only).
// Verified in the function lab (tests/lab/ZHM2Camera1stp_InitActionOffsets.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHM2Camera1stp_InitActionOffsets(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x165, 0x420C0000u);
    h2::wr<uint32_t>(self, 0x169, 0u);
    h2::wr<uint32_t>(self, 0x16D, 0u);
    h2::wr<uint32_t>(self, 0x171, 0x41F00000u);
    h2::wr<uint32_t>(self, 0x175, 0u);
    h2::wr<uint32_t>(self, 0x179, 0u);
    h2::wr<uint32_t>(self, 0x17D, 0u);
    h2::wr<uint32_t>(self, 0x181, 0xC25C0000u);
    h2::wr<uint32_t>(self, 0x185, 0u);
    h2::wr<uint32_t>(self, 0x189, 0u);
    h2::wr<uint32_t>(self, 0x18D, 0xC2C80000u);
    h2::wr<uint32_t>(self, 0x191, 0xC2480000u);
    h2::wr<uint32_t>(self, 0x195, 0u);
    h2::wr<uint32_t>(self, 0x199, 0xC1F00000u);
    h2::wr<uint32_t>(self, 0x19D, 0u);
    return 0u;
}

} // namespace h2::impl
