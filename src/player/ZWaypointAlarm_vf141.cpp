// ZWaypointAlarm vtable slot 141 -- 0x00510810 -- returns the dword global 0x0068EA34.
//
//   uint32_t __thiscall ZWaypointAlarm_vf141(ZWaypointAlarm* this);   // RET; `this` is not used
//
// return *(uint32_t*)0x0068EA34;          // mov eax,[0x0068EA34]; ret -- the full dword is the result
// Global read: 0x0068EA34 (r, 4 bytes, value). Verified in the function lab (tests/lab/ZWaypointAlarm_vf141.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZWaypointAlarm_vf141(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068EA34);
}

} // namespace h2::impl
