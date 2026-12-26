// ZWaypointBeacon vtable slot 5 -- 0x00510040 -- save the beacon waypoint to a save-game stream: the ZGEOM base first, then (only when that reports success) four values.
//
//   uint32_t __thiscall ZWaypointBeacon_vf005(ZWaypointBeacon* this, ZSaveGame* stream);  // RET 4; see EAX below
//
// r = 0x0043BBF0(this, stream);  if (AL(r) == 0) return r;     // ZGEOM_vf005 base save; EAX = its result in full (its AL is 0, bits 8..31 are whatever the callee left)
// 0x0042BD80(stream, (uint16_t)this->0x18)                     // ZSaveGame::operator<<(short), __thiscall on the stream, RET 4: the WORD is zero-extended to a dword argument
// 0x0042BDC0(stream, this->0x1E)                               // operator<<(int) of the dword at the unaligned offset +0x1E
// 0x0042BD80(stream, (uint16_t)this->0x1A)                     // word, zero-extended
// r2 = 0x0042BDC0(stream, this->0x22);                         // dword at the unaligned offset +0x22; every field is read from memory JUST BEFORE its call
// return (r2 & 0xFFFFFF00) | 1;                                // `mov al,1` sets only AL: bits 8..31 stay those of operator<<'s EAX (the real one returns `stream`)
//
// Verified in the function lab (tests/lab/ZWaypointBeacon_vf005.cpp), full EAX compared on both paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWaypointBeacon_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(rd<uint16_t>(self, 0x18)));
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1E));
    h2::callThis<uint32_t>(0x0042BD80, stream, static_cast<uint32_t>(rd<uint16_t>(self, 0x1A)));
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x22));
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
