// ZGEOM vtable slot 46 -- 0x0043D240 -- set / clear flag bit 0x01 of the dword at +0x14.
//
//   uint32_t __thiscall ZGEOM_vf046(ZGEOM* this, bool flag);                 // RET 4; only the low byte of the argument is tested; RETURNS the flags dword (callers use it)
//
// flag != 0: set bit 0x01 unless already set.   flag == 0: clear bit 0x01, but only if it is set and none of bits 0x02, 0x04, 0x08 is set.
// EAX at the RET = the dword at +0x14 as it is after the call (the new value when it was changed, the unchanged value otherwise).
//
// Verified in the function lab (tests/lab/ZGEOM_vf046.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf046(void* self, void* /*edx*/, uint8_t flag) {
    uint32_t flags = rd<uint32_t>(self, 0x14);
    if (flag != 0) {
        if (!(flags & 0x01)) { flags |= 0x01u; wr<uint32_t>(self, 0x14, flags); }
    } else {
        if ((flags & 0x01) && !(flags & 0x0E)) { flags &= 0xFFFFFFFEu; wr<uint32_t>(self, 0x14, flags); }
    }
    return flags;
}

} // namespace h2::impl
