// CElevatorIndicator::Save -- 0x004D3CE0 -- write the elevator indicator state to a save stream (elevator.cpp).
//
//   uint32_t __thiscall CElevatorIndicator_Save(CElevatorIndicator* this, ZSaveGame* save);   // RET 4; AL = 1, bits 8..31 = result of the last call
//
//   this+8 &= ~0x40;                                                  (clears flag 0x40; the original writes the AND result back before the first call)
//   I(v) = 0x0042BDC0(save, v)   ZSaveGame::operator<<(int), __thiscall, 1 stack arg (the VALUE), RET 4
//   I(*(this+0x72)); I(*(this+0x76)); I(*(this+0x7A)); I(*(this+0x7E)); I(*(this+0x82));       each dword read right before its own call
//   0x0042BEC0(save, this+0x86)   write 0x24 bytes (a POINTER argument), __thiscall, RET 4
//   return true;
//
// EAX AT THE RET: the original ends `mov al,1` after the 0x0042BEC0 call: only AL is written, bits 8..31 = the EAX of that call. 0x0042BEC0 is a direct callee whose
// every path ends `mov eax,esi` (returns its `this`, read from its asm), so no preload thunk is needed; the result is returned as (r & 0xFFFFFF00) | 1.
// Verified in the function lab (tests/lab/CElevatorIndicator_Save.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall CElevatorIndicator_Save(void* self, void* /*edx*/, void* save) {
    wr<uint32_t>(self, 0x8, rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDC0, save, rd<uint32_t>(self, 0x72));
    h2::callThis<uint32_t>(0x0042BDC0, save, rd<uint32_t>(self, 0x76));
    h2::callThis<uint32_t>(0x0042BDC0, save, rd<uint32_t>(self, 0x7A));
    h2::callThis<uint32_t>(0x0042BDC0, save, rd<uint32_t>(self, 0x7E));
    h2::callThis<uint32_t>(0x0042BDC0, save, rd<uint32_t>(self, 0x82));
    const uint32_t r = h2::callThis<uint32_t>(0x0042BEC0, save, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x86u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
