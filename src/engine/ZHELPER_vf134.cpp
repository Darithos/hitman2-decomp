// ZHELPER vtable slot 134 -- 0x00441D00 -- set / clear bit 0x8 of the dword at +0x18 from a dword argument, unless bit 0x2 or 0x4 is set.
//
//   uint32_t __thiscall ZHELPER_vf134(ZHELPER* this, uint32_t on);               // RET 4; the whole dword is tested for non-zero; RETURNS the flags dword (EAX, callers use it)
//
// If (flags & 0x6) != 0 (the low byte is tested) nothing happens; otherwise flags = on ? (flags | 0x8) : (flags & ~0x8).
// EAX AUDIT: the original keeps the flags dword in EAX on every path: the unchanged dword (bit 0x2/0x4 set) or the new value it stored.
// Verified in the function lab (tests/lab/ZHELPER_vf134.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHELPER_vf134(void* self, void* /*edx*/, uint32_t on) {
    uint32_t flags = rd<uint32_t>(self, 0x18);
    if (flags & 0x6) return flags;
    flags = on ? (flags | 0x8u) : (flags & ~0x8u);
    wr<uint32_t>(self, 0x18, flags);
    return flags;
}

} // namespace h2::impl
