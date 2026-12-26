// ZWaypointAlarm_vf130 -- 0x00527770 -- returns the dword at this+0x1C (unaligned allowed).
//
//   uint32_t __thiscall ZWaypointAlarm_vf130(void* this);   // RET
//
// EAX at the RET: the whole EAX is written (`mov eax,[ecx+0x1C]`): the loaded dword.
// Verified in the function lab (tests/lab/ZWaypointAlarm_vf130.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWaypointAlarm_vf130(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x1C);
}

} // namespace h2::impl
