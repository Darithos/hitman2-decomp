// ZWaypointAlarm constructor -- 0x005100E0 -- run the base constructor 0x00455100, clear three fields, then set the ZWaypointAlarm vtable 0x00658920.
//
//   ZWaypointAlarm* __thiscall ZWaypointAlarm_ctor(ZWaypointAlarm* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 12; returns this in EAX
//
// callThis(0x00455100, this, a1, a2, a3)   (__thiscall, RET 12; its result is ignored)
// this+0x18 = 0 (dword)   this+0x20 = 0 (BYTE only: +0x21..+0x23 keep what the base constructor left)   this+0x1C = 0 (dword)
// this+0x00 = 0x00658920 (vtable; written after the base constructor, which stores its own vtable there)
// return this.
// Verified in the function lab (tests/lab/ZWaypointAlarm_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWaypointAlarm_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x18, 0);
    wr<uint8_t>(self, 0x20, 0);
    wr<uint32_t>(self, 0x1C, 0);
    wr<uint32_t>(self, 0x00, 0x00658920);
    return self;
}

} // namespace h2::impl
