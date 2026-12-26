// ZWaypointAlarm_vf132 -- 0x00510120 -- stores the low byte of the stack argument at this+0x20; AL = that byte (EAX bits 8..31 are the caller's).
//
//   uint8_t __thiscall ZWaypointAlarm_vf132(void* this, uint8_t v);   // RET 4; AL only
//
// EAX at the RET: `mov al,[esp+4]` defines ONLY AL: bits 8..31 are the CALLER's EAX on entry -> `entryEax` (the hook stub copies the caller's EAX into EDX); AL = the stored byte.
// Verified in the function lab (tests/lab/ZWaypointAlarm_vf132.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWaypointAlarm_vf132(void* self, uint32_t entryEax, uint32_t v) {
    wr<uint8_t>(self, 0x20, static_cast<uint8_t>(v));
    return (entryEax & 0xFFFFFF00u) | (v & 0xFFu);
}

} // namespace h2::impl
