// ZWaypointAlarm vtable slot 135 -- 0x00510780 -- returns the dword global 0x0068E8D4.
//
//   uint32_t __thiscall ZWaypointAlarm_vf135(ZWaypointAlarm* this);   // RET; `this` is not used
//
// return *(uint32_t*)0x0068E8D4;          // mov eax,[0x0068E8D4]; ret -- the full dword is the result
// Global read: 0x0068E8D4 (r, 4 bytes, value). Verified in the function lab (tests/lab/ZWaypointAlarm_vf135.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZWaypointAlarm_vf135(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068E8D4);
}

} // namespace h2::impl
