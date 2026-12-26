// ZWaypointCover vtable slot 6 -- 0x0050EDF0 -- load the cover waypoint from a save-game stream: base part first, then the two own fields (read straight into this+0x18 / this+0x20).
//
//   uint32_t __thiscall ZWaypointCover_vf006(ZWaypointCover* this, ZLoadGame* stream);        // RET 4; success flag in AL, see "EAX" below
//
// r1 = 0x0043BC30(this, stream)               (ZGEOM_vf006 = base-class load, __thiscall, RET 4)
// if (AL(r1) == 0) return r1;                 (early RET: EAX = r1 untouched, bits 8..31 are the callee's)
// 0x0042BDE0(stream, this + 0x18)             (ZLoadGame operator>>(int*), __thiscall on the STREAM, RET 4; result ignored)
// r3 = 0x0042BE20(stream, this + 0x20)        (ZLoadGame operator>>(bool*), __thiscall on the stream, RET 4)
// AL = 1; return                              -> EAX = (r3 & 0xFFFFFF00) | 1: only AL is written, bits 8..31 stay whatever the LAST call (0x0042BE20) left in EAX.
//
// The two pointers are this+0x18 and this+0x20 (the callee writes through them: 4 bytes and 1 byte). EAX is built from r3 on purpose (not a bool, not 0/1).
// Verified in the function lab (tests/lab/ZWaypointCover_vf006.cpp), full 32-bit EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWaypointCover_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x0043BC30, self, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream)));
    if ((r1 & 0xFFu) == 0u) return r1;
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x18);
    const uint32_t r3 = h2::callThis<uint32_t>(0x0042BE20, stream, static_cast<uint8_t*>(self) + 0x20);
    return (r3 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
