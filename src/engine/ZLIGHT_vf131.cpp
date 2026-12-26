// ZLIGHT vtable slot 131 -- 0x0043A4E0 -- set (flag != 0) or clear bit 0x8 of the dword at +0x18; only the low byte of the argument is tested.
//
//   uint32_t __thiscall ZLIGHT_vf131(ZLIGHT* this, bool flag);               // RET 4; RETURNS the new value of the dword at +0x18 (EAX = what was just stored; callers use it)
//
// Verified in the function lab (tests/lab/ZLIGHT_vf131.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIGHT_vf131(void* self, void* /*edx*/, uint32_t flag) {
    const uint32_t v = rd<uint32_t>(self, 0x18);
    const uint32_t nv = (flag & 0xFF) ? (v | 0x8u) : (v & ~0x8u);
    wr<uint32_t>(self, 0x18, nv);
    return nv;
}

} // namespace h2::impl
