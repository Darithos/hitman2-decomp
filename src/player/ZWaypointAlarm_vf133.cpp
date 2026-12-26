// ZWaypointAlarm vtable slot 133 -- 0x00510750 -- returns the dword global 0x0068E878.
//
//   uint32_t __thiscall ZWaypointAlarm_vf133(ZWaypointAlarm* this);   // RET; `this` is not used
//
// return *(uint32_t*)0x0068E878;          // mov eax,[0x0068E878]; ret -- the full dword is the result (not an object pointer)
// Global read: 0x0068E878 (r, 4 bytes, value). Verified in the function lab (tests/lab/ZWaypointAlarm_vf133.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZWaypointAlarm_vf133(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068E878);
}

} // namespace h2::impl
