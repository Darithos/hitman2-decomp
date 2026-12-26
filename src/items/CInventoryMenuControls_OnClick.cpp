// CInventoryMenuControls_OnClick -- 0x00547AE0 -- (inventorymenu.cpp) vtable method (referenced only from the vtable slot at 0x0065B8B0): set the "clicked" flag this->0xA1 = 1 and return 0.
//
//   uint32_t __thiscall CInventoryMenuControls_OnClick(void* this, uint32_t a1, uint32_t a2);   // RET 8; both arguments unused
//
//   this->0xA1 = 1;
//   return entryEax & 0xFFFFFF00;                                // `xor al,al` clears only AL: EAX bits 8..31 are the CALLER's EAX (entryEax)
//
// No direct caller: the convention comes from the asm (`mov [ecx+0xa1],1`, `ret 8`). The hook stub copies the caller's EAX into EDX for the parameter named entryEax.
// Verified in the function lab (tests/lab/CInventoryMenuControls_OnClick.cpp), original entered through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CInventoryMenuControls_OnClick(void* self, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/) {
    h2::wr<uint8_t>(self, 0xA1, 1);
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
