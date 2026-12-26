// ZMovementAction_WantControl -- 0x0045B0A0 -- ZMovementAction::WantControl (PS2 name): does the action want control of the actor? True when the owner's flag word at +0x440 has bit 0x00800000 set
// and this+0x20 (the "running" byte) is non-zero.
//
//   bool-in-AL __thiscall ZMovementAction_WantControl(void* this, a1, a2, a3);    // RET 0xC (three stack arguments, none used); vtable slot 3 of 0x006467E0 (0x006467EC) and the call at 0x0052B3B8
//
//   owner = [this+4] ;                                   // `mov eax,[ecx+4]` : EAX = owner pointer (all of EAX)
//   if ([owner+0x440] & 0x00800000) AL = ([this+0x20] != 0) ; else AL = 0 ;     // `test al,al ; setnz al` / `xor al,al`
//   EAX AT THE RET: the owner pointer with ONLY AL replaced: (owner & 0xFFFFFF00) | al   (bits 8..31 are the owner pointer's)
//
// Verified in the function lab (tests/lab/ZMovementAction_WantControl.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZMovementAction_WantControl(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    const uint32_t owner = h2::rd<uint32_t>(self, 4);
    uint32_t al = 0u;
    if (h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(owner)), 0x440) & 0x00800000u) {
        al = (h2::rd<uint8_t>(self, 0x20) != 0) ? 1u : 0u;
    }
    return (owner & 0xFFFFFF00u) | al;
}

} // namespace h2::impl
