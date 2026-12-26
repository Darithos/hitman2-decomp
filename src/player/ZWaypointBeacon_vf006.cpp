// ZWaypointBeacon vtable slot 6 -- 0x00510090 -- load the beacon waypoint from a load-game stream: the ZGEOM base first, then (only when that reports success) four values.
//
//   uint32_t __thiscall ZWaypointBeacon_vf006(ZWaypointBeacon* this, ZLoadGame* stream);  // RET 4; see EAX below
//
// r = 0x0043BC30(this, stream);  if (AL(r) == 0) return r;     // ZGEOM_vf006 base load; EAX = its result in full (its AL is 0, bits 8..31 are whatever the callee left)
// 0x0042BDA0(stream, this + 0x18)                              // ZLoadGame::operator>>(short*), __thiscall on the stream, RET 4: reads 2 bytes into this+0x18
// 0x0042BDE0(stream, this + 0x1E)                              // operator>>(int*): reads 4 bytes into the unaligned dword at +0x1E
// 0x0042BDA0(stream, this + 0x1A)                              // 2 bytes into this+0x1A
// r2 = 0x0042BDE0(stream, this + 0x22);                        // 4 bytes into the unaligned dword at +0x22
// return (r2 & 0xFFFFFF00) | 1;                                // `mov al,1` sets only AL: bits 8..31 stay those of operator>>'s EAX (the real one returns `stream`)
//
// Verified in the function lab (tests/lab/ZWaypointBeacon_vf006.cpp), full EAX compared on both paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWaypointBeacon_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BC30, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    uint8_t* const p = static_cast<uint8_t*>(self);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x18);
    h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x1E);
    h2::callThis<uint32_t>(0x0042BDA0, stream, p + 0x1A);
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDE0, stream, p + 0x22);
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
