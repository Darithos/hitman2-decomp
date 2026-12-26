// ZWaypointAlarm vtable slot 139 -- 0x005107E0 -- returns the dword global 0x0068E9D8.
//
//   uint32_t __thiscall ZWaypointAlarm_vf139(ZWaypointAlarm* this);   // RET; `this` is not used
//
// return *(uint32_t*)0x0068E9D8;          // mov eax,[0x0068E9D8]; ret -- the full dword is the result
// Global read: 0x0068E9D8 (r, 4 bytes, value). Verified in the function lab (tests/lab/ZWaypointAlarm_vf139.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZWaypointAlarm_vf139(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068E9D8);
}

} // namespace h2::impl
