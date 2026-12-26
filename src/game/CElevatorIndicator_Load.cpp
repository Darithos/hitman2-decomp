// CElevatorIndicator::Load -- 0x004D3D40 -- read the elevator indicator state from a save stream (elevator.cpp).
//
//   uint32_t __thiscall CElevatorIndicator_Load(CElevatorIndicator* this, ZSaveGame* load);   // RET 4; AL = 1, bits 8..31 = result of the last call
//
//   this+8 &= ~0x40;                                                  (the AND result is written back before the first call)
//   0x0042BDE0(load, this+0x72), (load, this+0x76), (load, this+0x7A), (load, this+0x7E), (load, this+0x82)   read a dword into the POINTER argument, __thiscall, RET 4
//   0x0042BEE0(load, this+0x86)   read 0x24 bytes into the pointer, __thiscall, RET 4
//   return true;
//
// EAX AT THE RET: the original ends `mov al,1` after the 0x0042BEE0 call: only AL is written, bits 8..31 = the EAX of that call. 0x0042BEE0 is a direct callee whose
// every path ends `mov eax,esi` (returns its `this`, read from its asm), so no preload thunk is needed; the result is returned as (r & 0xFFFFFF00) | 1.
// Verified in the function lab (tests/lab/CElevatorIndicator_Load.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall CElevatorIndicator_Load(void* self, void* /*edx*/, void* load) {
    const uint32_t base = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    wr<uint32_t>(self, 0x8, rd<uint32_t>(self, 0x8) & 0xFFFFFFBFu);
    h2::callThis<uint32_t>(0x0042BDE0, load, base + 0x72u);
    h2::callThis<uint32_t>(0x0042BDE0, load, base + 0x76u);
    h2::callThis<uint32_t>(0x0042BDE0, load, base + 0x7Au);
    h2::callThis<uint32_t>(0x0042BDE0, load, base + 0x7Eu);
    h2::callThis<uint32_t>(0x0042BDE0, load, base + 0x82u);
    const uint32_t r = h2::callThis<uint32_t>(0x0042BEE0, load, base + 0x86u);
    return (r & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
