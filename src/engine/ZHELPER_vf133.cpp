// ZHELPER vtable slot 133 -- 0x00441D30 -- set / clear bit 0x4 of the dword at +0x18 from a dword argument, unless bit 0x2 or 0x8 is set.
//
//   uint32_t __thiscall ZHELPER_vf133(ZHELPER* this, uint32_t on);               // RET 4; the whole dword is tested for non-zero; RETURNS the flags dword (EAX, callers use it)
//
// If (flags & 0xA) != 0 (the low byte is tested) nothing happens; otherwise flags = on ? (flags | 0x4) : (flags & ~0x4).
// EAX AUDIT: the original keeps the flags dword in EAX on every path: the unchanged dword (bit 0x2/0x8 set) or the new value it stored.
// Verified in the function lab (tests/lab/ZHELPER_vf133.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHELPER_vf133(void* self, void* /*edx*/, uint32_t on) {
    uint32_t flags = rd<uint32_t>(self, 0x18);
    if (flags & 0xA) return flags;
    flags = on ? (flags | 0x4u) : (flags & ~0x4u);
    wr<uint32_t>(self, 0x18, flags);
    return flags;
}

} // namespace h2::impl
