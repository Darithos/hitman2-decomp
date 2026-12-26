// ZGEOM vtable slot 47 -- 0x0043D270 -- set / clear flag bit 0x08 of the dword at +0x14 (setting also sets bit 0x01).
//
//   uint32_t __thiscall ZGEOM_vf047(ZGEOM* this, bool flag);                 // RET 4; only the low byte of the argument is tested; RETURNS the resulting flags (callers read EAX)
//
// flag != 0: if bit 0x08 is clear, OR in 0x09.   flag == 0: if bit 0x08 is set, clear it.
//
// EAX AT THE RET: the original loads the flags into EAX (`mov eax,[this+0x14]`) and modifies that register before storing it, so on every path EAX = the flags
// as they are after the call (the stored value, or the unchanged flags when nothing is stored).
// Verified in the function lab (tests/lab/ZGEOM_vf047.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf047(void* self, void* /*edx*/, uint8_t flag) {
    uint32_t flags = rd<uint32_t>(self, 0x14);
    if (flag != 0) {
        if (!(flags & 0x08)) { flags |= 0x09u; wr<uint32_t>(self, 0x14, flags); }
    } else {
        if (flags & 0x08) { flags &= 0xFFFFFFF7u; wr<uint32_t>(self, 0x14, flags); }
    }
    return flags;
}

} // namespace h2::impl
