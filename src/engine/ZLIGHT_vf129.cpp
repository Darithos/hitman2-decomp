// ZLIGHT vtable slot 129 -- 0x00442B60 -- set bit 0x2000 of the object's flags (via the 0x005BBFA0 flag setter), then OR 9 into the light's own flags.
//
//   uint32_t __thiscall ZLIGHT_vf129(ZLIGHT* this);        // plain RET; EAX = the result of the 0x005BBFA0 call (NOT void: the `or [esi+0x18],9` does not touch EAX)
//
// r = 0x005BBFA0(*(this + 0x08), 0x2000, 0)   (__thiscall on the object at this+8, RET 8; asm pushes 0 first, then 0x2000, so the C arguments are (0x2000, 0))
// *(uint32_t*)(this + 0x18) |= 9;
// return r;
//
// EAX AT THE RET: 0x005BBFA0 writes all of EAX on every path (every path runs through `mov eax,edi; or eax,ebp` at 0x005BBFFB before its own epilogue), so a plain call returns exactly
// what the original leaves; no entry-EAX preload is needed. Its value is an incidental intermediate of that function, but a caller could read it, so it is returned.
// Verified in the function lab (tests/lab/ZLIGHT_vf129.cpp), full 32-bit EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIGHT_vf129(void* self, void* /*edx*/) {
    const uint32_t r = h2::callThis<uint32_t>(0x005BBFA0, h2::rdp(self, 0x08), 0x2000u, 0u);
    wr<uint32_t>(self, 0x18, rd<uint32_t>(self, 0x18) | 0x9u);
    return r;
}

} // namespace h2::impl
