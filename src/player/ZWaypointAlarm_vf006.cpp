// ZWaypointAlarm vtable slot 6 -- 0x005102A0 -- load the alarm waypoint from a load-game stream: the ZGEOM base first, then (only when that reports success) three values.
//
//   uint32_t __thiscall ZWaypointAlarm_vf006(ZWaypointAlarm* this, ZLoadGame* stream);    // RET 4; see EAX below
//
// r = 0x0043BC30(this, stream);  if (AL(r) == 0) return r;     // ZGEOM_vf006 base load; EAX = its result in full (its AL is 0, bits 8..31 are whatever the callee left)
// 0x0042BDE0(stream, this + 0x18)                              // ZLoadGame::operator>>(int*), __thiscall on the stream, RET 4: reads 4 bytes into this+0x18
// 0x0042BE20(stream, this + 0x20)                              // ZLoadGame::operator>>(bool*): reads 1 byte into this+0x20
// 0x0042BDE0(stream, &v);  this->0x1C = v;                    // v is a 4-byte stack slot: it is the ORIGINAL'S OWN ARGUMENT SLOT (`lea edx,[esp+0xC]` at the third call is the address
//                                                              // of [esp+4] at entry = the `stream` argument), so if the callee writes nothing this+0x1C receives the stream POINTER;
//                                                              // EDI keeps the stream pointer for the calls, it is never re-read from the slot. v starts as the stream pointer.
// return (v & 0xFFFFFF00) | 1;                                 // `mov eax,[esp+0xC]` (v) overwrites the third call's result, then `mov al,1` sets only AL: bits 8..31 of EAX are those of v
//                                                              // (the value just read, or the stream pointer if the callee wrote nothing), NOT of operator>>'s result
//
// Verified in the function lab (tests/lab/ZWaypointAlarm_vf006.cpp), full EAX compared on both paths. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWaypointAlarm_vf006(void* self, void* /*edx*/, void* stream) {
    const uint32_t r = h2::callThis<uint32_t>(0x0043BC30, self, stream);
    if ((r & 0xFFu) == 0u) return r;
    h2::callThis<uint32_t>(0x0042BDE0, stream, static_cast<uint8_t*>(self) + 0x18);
    h2::callThis<uint32_t>(0x0042BE20, stream, static_cast<uint8_t*>(self) + 0x20);
    uint32_t v = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(stream));            // the argument slot the original reuses as the destination
    h2::callThis<uint32_t>(0x0042BDE0, stream, &v);
    wr<uint32_t>(self, 0x1C, v);
    return (v & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
