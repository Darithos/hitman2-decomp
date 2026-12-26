// ZLIGHT vtable slot 128 -- 0x00442B40 -- clear bit 0x2000 of the object's flags (via the 0x005BBFA0 flag setter), then set the light's own flag bits: clear bit 0, set bit 3.
//
//   uint32_t __thiscall ZLIGHT_vf128(ZLIGHT* this);        // plain RET; EAX = the new flags dword that was stored at this+0x18 (NOT void: `mov eax,[esi+0x18]; and; or; mov [esi+0x18],eax`)
//
// 0x005BBFA0(*(this + 0x08), 0, 0x2000)       (__thiscall on the object at this+8, RET 8; asm pushes 0x2000 first, then 0, so the C arguments are (0, 0x2000); its result is ignored)
// flags = *(uint32_t*)(this + 0x18)           (read AFTER the call: memory is re-read)
// flags = (flags & 0xFFFFFFFE) | 8;  *(uint32_t*)(this + 0x18) = flags;  return flags;
// Verified in the function lab (tests/lab/ZLIGHT_vf128.cpp), full 32-bit EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIGHT_vf128(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(self, 0x08), 0u, 0x2000u);
    const uint32_t flags = (rd<uint32_t>(self, 0x18) & 0xFFFFFFFEu) | 0x8u;
    wr<uint32_t>(self, 0x18, flags);
    return flags;
}

} // namespace h2::impl
