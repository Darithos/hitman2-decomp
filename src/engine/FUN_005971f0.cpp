// FUN_005971f0 -- 0x005971F0 -- movealongpath.cpp (CMoveAlongPath): "has a path object" getter: `mov eax,[ecx+0x4F] ; test eax,eax ; setnz al ; ret`.
//
//   uint32_t __thiscall FUN_005971f0(void* this);     // plain RET, no stack argument (callers 0x005925BA, 0x0059297B, 0x00597203)
//
//   v = [this+0x4F];                                  // the field sits at an ODD offset (packed class): unaligned dword read
//   return (v & 0xFFFFFF00) | (v != 0);              // `setnz al` writes only AL: EAX bits 8..31 stay the loaded value's
//
// EAX (R1): partial write. The load writes all of EAX first, so there is no dependence on the caller's EAX (no entryEax), but bits 8..31 are the field's bits 8..31 (not zero).
// Verified in the function lab (tests/lab/FUN_005971f0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005971f0(void* self, void* /*edx*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x4F);
    return (v & 0xFFFFFF00u) | (v != 0u ? 1u : 0u);
}

} // namespace h2::impl
