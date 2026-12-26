// ZHM2OverlayCamera vtable slot 111 -- 0x004EF5A0 -- copy another camera into this one: base copy 0x00430450, then the two overlay dwords at +0x192 and +0x196.
//
//   uint32_t __thiscall ZHM2OverlayCamera_vf111(ZHM2OverlayCamera* this, const void* other);   // RET 4; EAX = other->0x192 as read after the base copy (a loaded dword, see below)
//
// 0x00430450(this, other)                  -- __thiscall, 1 stack argument (a `jmp` into 0x0043C870 -> the vtable's slot 19); result ignored
// a = other->0x192;  this->0x192 = a;      (dwords, unaligned; read AFTER the call)
// b = other->0x196;  this->0x196 = b;      (read after the first store, as in the original: matters only when the two objects overlap)
// return a;                                -- `mov eax,[edi+0x192]` is the last write to EAX; the second load goes through ECX
// Verified in the function lab (tests/lab/ZHM2OverlayCamera_vf111.cpp), full EAX compared, including partly overlapping this/other objects. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHM2OverlayCamera_vf111(void* self, void* /*edx*/, const void* other) {
    h2::callThis<uint32_t>(0x00430450, self, other);
    const uint32_t a = rd<uint32_t>(other, 0x192);
    wr<uint32_t>(self, 0x192, a);
    const uint32_t b = rd<uint32_t>(other, 0x196);
    wr<uint32_t>(self, 0x196, b);
    return a;
}

} // namespace h2::impl
