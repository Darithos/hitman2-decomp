// ZMovementAction_AnimEnd -- 0x0045B0C0 -- ZMovementAction::AnimEnd (PS2 name): clear the byte at this+0x20. `mov byte ptr [ecx+0x20],0 ; ret`.
//
//   uint32_t __thiscall ZMovementAction_AnimEnd(void* this);     // plain RET, no stack argument; referenced only by the vtable slot 7 of 0x006467E0 (data ref 0x006467FC): no direct caller
//
//   byte [this+0x20] = 0 ;
// EAX: the original never writes EAX, so the CALLER's EAX comes back unchanged: `entryEax` (the hook stub passes the caller's EAX in EDX), returned as is.
// Verified in the function lab (tests/lab/ZMovementAction_AnimEnd.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZMovementAction_AnimEnd(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0x20, 0u);
    return entryEax;
}

} // namespace h2::impl
