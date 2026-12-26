// ZHM2MovementStand_GetLeanActive -- 0x0052A570 -- is the stand movement leaning? (vtable-only caller 0x00659788.)
//
//   uint32_t __thiscall ZHM2MovementStand_GetLeanActive(void* this);     // plain RET, no stack argument; EAX = 0 or 1 (all of EAX: `xor eax,eax` / `mov eax,1`)
//
//   if (this->[0x368] (byte) != 0) return 0;
//   owner = this->[4];
//   return (owner->[0x440] & 0x6000) != 0;      // `test ch,0x60` of the dword at owner+0x440: bits 13 and 14
//
// Verified in the function lab (tests/lab/ZHM2MovementStand_GetLeanActive.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHM2MovementStand_GetLeanActive(void* self, void* /*edx*/) {
    if (h2::rd<uint8_t>(self, 0x368) != 0) return 0u;
    void* const owner = h2::rdp(self, 4);
    return (h2::rd<uint32_t>(owner, 0x440) & 0x6000u) != 0u ? 1u : 0u;
}

} // namespace h2::impl
