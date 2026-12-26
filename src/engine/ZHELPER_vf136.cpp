// ZHELPER vtable slot 136 -- 0x00441D90 -- set / clear bit 0x1 of the dword at +0x18 from a dword argument (no other condition).
//
//   uint32_t __thiscall ZHELPER_vf136(ZHELPER* this, uint32_t on);               // RET 4; the whole dword is tested for non-zero; RETURNS the new flags dword (EAX, callers use it)
//
// EAX AUDIT: the original leaves the value it stored (flags | 0x1, or flags & ~0x1) in EAX.
// Verified in the function lab (tests/lab/ZHELPER_vf136.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHELPER_vf136(void* self, void* /*edx*/, uint32_t on) {
    const uint32_t flags = rd<uint32_t>(self, 0x18);
    const uint32_t nf = on ? (flags | 0x1u) : (flags & ~0x1u);
    wr<uint32_t>(self, 0x18, nf);
    return nf;
}

} // namespace h2::impl
