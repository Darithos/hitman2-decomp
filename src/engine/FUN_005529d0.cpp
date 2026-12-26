// FUN_005529d0 -- 0x005529D0 (saveinv.cpp, CSaveInventory family, unnamed) -- clear the first two dwords of the object: `mov [ecx],0 ; mov [ecx+4],0 ; ret`.
//
//   uint32_t __thiscall FUN_005529d0(void* this);     // plain RET, no stack argument; EAX is NEVER written: the caller's EAX comes back unchanged
//
//   this->0x00 = 0; this->0x04 = 0;
//   return entryEax;                                  // the hook stub copies the caller's EAX into EDX (second parameter `entryEax`)
//
// Callers: FUN_005528e0 (0x005528E3), FUN_005554e0 (0x005554EA), direct calls with ECX = this.
// Verified in the function lab (tests/lab/FUN_005529d0.cpp), full EAX against a random entry EAX through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005529d0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x00, 0u);
    h2::wr<uint32_t>(self, 0x04, 0u);
    return entryEax;
}

} // namespace h2::impl
