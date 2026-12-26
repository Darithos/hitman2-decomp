// ZWaypointAlarm vtable slot 5 -- 0x00510250 -- save the alarm waypoint to a save-game stream: the ZGEOM base first, then (only when that reports success) three values.
//
//   uint32_t __thiscall ZWaypointAlarm_vf005(ZWaypointAlarm* this, ZSaveGame* stream);    // RET 4; see EAX below
//
// r = 0x0043BBF0(this, stream);  if (AL(r) == 0) return r;     // ZGEOM_vf005 base save; EAX = its result in full (its AL is 0, bits 8..31 are whatever the callee left)
// 0x0042BDC0(stream, this->0x18)                               // ZSaveGame::operator<<(int), __thiscall on the stream, RET 4
// 0x0042BE00(stream, (uint8_t)this->0x20)                      // ZSaveGame::operator<<(bool): the BYTE is zero-extended to a dword argument (`xor ecx,ecx; mov cl,[esi+0x20]`)
// r2 = 0x0042BDC0(stream, this->0x1C);                         // each field is read from memory JUST BEFORE its call (a callee may change the object in between)
// return (r2 & 0xFFFFFF00) | 1;                                // `mov al,1` sets only AL: bits 8..31 stay those of operator<<'s EAX (the real one returns `stream`)
//
// Verified in the function lab (tests/lab/ZWaypointAlarm_vf005.cpp), full EAX compared on both paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWaypointAlarm_vf005(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BBF0, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x18));
    h2::callThis<uint32_t>(0x0042BE00, stream, static_cast<uint32_t>(rd<uint8_t>(self, 0x20)));
    const uint32_t r2 = h2::callThis<uint32_t>(0x0042BDC0, stream, rd<uint32_t>(self, 0x1C));
    return (r2 & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
