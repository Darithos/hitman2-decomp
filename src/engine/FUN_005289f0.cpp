// FUN_005289f0 -- 0x005289F0 -- getter through the owner pointer: a byte field of the owner (callers: ControlBodyTurnBase 0x00528C54, FUN_005291B0 0x005291B5 `call ; test al,al`).
//
//   uint32_t __thiscall FUN_005289f0(void* this);     // plain RET, no stack argument; EAX = (owner & 0xFFFFFF00) | byte [owner+0x11E0], owner = this->[4]
//
//   mov eax,[ecx+4] ; mov al,[eax+0x11E0] ; ret      -> `mov al,..` replaces only AL: bits 8..31 are the owner POINTER's (declared uint32_t, not bool; callers test AL only)
//
// Verified in the function lab (tests/lab/FUN_005289f0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005289f0(void* self, void* /*edx*/) {
    void* const owner = h2::rdp(self, 4);
    const uint32_t p = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(owner));
    return (p & 0xFFFFFF00u) | h2::rd<uint8_t>(owner, 0x11E0);
}

} // namespace h2::impl
