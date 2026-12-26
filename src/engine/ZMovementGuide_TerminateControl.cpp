// ZMovementGuide_TerminateControl -- 0x004597C0 -- (vtable slot 2 of the ZMovementGuide vtable 0x00646758, also data ref 0x00659928) is the control gone? True when the dword at this+0x450 is 0.
//   `mov eax,[ecx+0x450] ; test eax,eax ; setz al ; ret`
//
//   uint32_t __thiscall ZMovementGuide_TerminateControl(void* this);    // plain RET; EAX = ([this+0x450] & 0xFFFFFF00) | ([this+0x450] == 0)
//
// EAX AT THE RET: `mov eax,[ecx+0x450]` writes all of EAX, `setz al` replaces only AL, so bits 8..31 are the upper 24 bits of the loaded dword (NOT zero, NOT the caller's EAX):
// no entryEax. Callers read AL (vtable slot, no direct caller), but the full value is reproduced.
// Verified in the function lab (tests/lab/ZMovementGuide_TerminateControl.cpp, full EAX compared). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZMovementGuide_TerminateControl(void* self, void* /*edx*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x450);
    return (v & 0xFFFFFF00u) | (v == 0u ? 1u : 0u);
}

} // namespace h2::impl
