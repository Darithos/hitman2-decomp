// ZGEOM vtable slot 52 -- 0x0043D2A0 -- set / clear flag bit 0x04 of the dword at +0x14 (setting also sets bit 0x01).
// 
//   uint32_t __thiscall ZGEOM_vf052(ZGEOM* this, bool flag);                 // RET 4; only the low byte of the argument is tested; RETURNS the flags dword (callers use EAX)
//
// flag != 0: if bit 0x04 is clear, OR in 0x05.   flag == 0: if bit 0x04 is set, clear it.
// EAX AT THE RET: the original keeps the flags dword in EAX on every path (loaded from +0x14, then OR 5 / AND ~4 when it modifies it), so the result is the
// value of the dword at this->0x14 after the call (the new value when it was changed, the old one otherwise).
//
// Verified in the function lab (tests/lab/ZGEOM_vf052.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf052(void* self, void* /*edx*/, uint8_t flag) {
    uint32_t flags = rd<uint32_t>(self, 0x14);
    if (flag != 0) {
        if (!(flags & 0x04)) { flags |= 0x05u; wr<uint32_t>(self, 0x14, flags); }
    } else {
        if (flags & 0x04) { flags &= 0xFFFFFFFBu; wr<uint32_t>(self, 0x14, flags); }
    }
    return flags;
}

} // namespace h2::impl
