// CLevelControl_IncHeadshots -- 0x00507BB0 -- `++[this+0x208]` (headshot counter): `inc dword ptr [ecx+0x208] ; ret`.
//
//   uint32_t __thiscall CLevelControl_IncHeadshots(void* this);   // plain RET, no stack argument; EAX is NEVER written: the caller's EAX comes back unchanged (`entryEax`)
//
//   [this+0x208] += 1;                    // an unaligned dword read-modify-write, wraps at 2^32; flags are not used by any caller
//   return entryEax;
// No direct caller (vtable slot 37 of the CLevelControl vtables only).
// Verified in the function lab (tests/lab/CLevelControl_IncHeadshots.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CLevelControl_IncHeadshots(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x208, h2::rd<uint32_t>(self, 0x208) + 1u);
    return entryEax;
}

} // namespace h2::impl
