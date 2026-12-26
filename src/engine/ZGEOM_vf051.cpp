// ZGEOM vtable slot 51 -- 0x0043D220 -- set (flag != 0) or clear bit 0x10 of the flags dword at +0x14.
//
//   uint32_t __thiscall ZGEOM_vf051(ZGEOM* this, bool flag);                 // RET 4; only the low byte of the argument is tested; RETURNS the new flags (callers read EAX)
//
// The original leaves the value it just stored in EAX (`mov eax,[this+0x14]; or/and eax,..; mov [this+0x14],eax`).
// Verified in the function lab (tests/lab/ZGEOM_vf051.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf051(void* self, void* /*edx*/, uint8_t flag) {
    const uint32_t flags = rd<uint32_t>(self, 0x14);
    const uint32_t nf = flag != 0 ? (flags | 0x10u) : (flags & 0xFFFFFFEFu);
    wr<uint32_t>(self, 0x14, nf);
    return nf;
}

} // namespace h2::impl
