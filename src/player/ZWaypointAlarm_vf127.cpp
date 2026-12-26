// ZWaypointAlarm vtable slot 127 -- 0x00510130 -- scalar deleting destructor: run the destructor body 0x00510150 and, when bit 0 of the flag is set, free the object with 0x0043EE40.
//
//   ZWaypointAlarm* __thiscall ZWaypointAlarm_vf127(ZWaypointAlarm* this, uint32_t flags);      // RET 4; returns this in EAX
//
// callThis(0x00510150, this)                        (__thiscall, plain RET, no stack argument; its result is ignored)
// if (flags & 1) callCdecl(0x0043EE40, this)        (__cdecl, 1 stack argument = the object, popped by the caller `add esp,4`; result ignored)
// return this.     (the original tests only the low byte of the flag: `test byte [esp+8],1`, i.e. bit 0)
// Verified in the function lab (tests/lab/ZWaypointAlarm_vf127.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWaypointAlarm_vf127(void* self, void* /*edx*/, uint32_t flags) {
    h2::callThis<uint32_t>(0x00510150, self);
    if (flags & 1u) h2::callCdecl<uint32_t>(0x0043EE40, self);
    return self;
}

} // namespace h2::impl
