// FUN_005529c0 -- 0x005529C0 (saveinv.cpp, CSaveInventory family, unnamed) -- clear the first dword of the object: `mov dword ptr [ecx],0 ; ret`.
//
//   uint32_t __thiscall FUN_005529c0(void* this);     // plain RET, no stack argument; EAX is NEVER written: the caller's EAX comes back unchanged
//
//   this->0x00 = 0;
//   return entryEax;                                  // the hook stub copies the caller's EAX into EDX (second parameter `entryEax`)
//
// Caller: FUN_00555300 (0x00555315), a direct call with ECX = this.
// Verified in the function lab (tests/lab/FUN_005529c0.cpp), full EAX against a random entry EAX through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005529c0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x00, 0u);
    return entryEax;
}

} // namespace h2::impl
