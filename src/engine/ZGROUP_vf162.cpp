// ZGROUP vtable slot 162 -- 0x004405C0 -- modify the flags dword at +0x30: clear the bits in `clear`, then set the bits in `set`.
//
//   uint32_t __thiscall ZGROUP_vf162(ZGROUP* this, uint32_t set, uint32_t clear);   // RET 8;  flags = (flags & ~clear) | set;  EAX = the new flags (callers use it)
//
// (It was `void` until 2026-10-11: the original computes the new flags in EAX, stores them and returns without touching EAX again.)
// Verified in the function lab (tests/lab/ZGROUP_vf162.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf162(void* self, void* /*edx*/, uint32_t set, uint32_t clear) {
    const uint32_t flags = (rd<uint32_t>(self, 0x30) & ~clear) | set;
    wr<uint32_t>(self, 0x30, flags);
    return flags;
}

} // namespace h2::impl
