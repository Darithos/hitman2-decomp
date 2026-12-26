// ZWaypointCover vtable slot 131 -- 0x0050F320 -- store two arguments into two consecutive global dwords.
//
//   uint32_t __thiscall ZWaypointCover_vf131(ZWaypointCover* this, uint32_t a, uint32_t b);      // RET 8; `this` is not used; RETURNS a (EAX = the first argument)
//
// [0x0068E380] = a;  [0x0068E384] = b;  return a;      // `mov eax,[esp+4]` stays in EAX at the RET: callers may read it
// Globals written: 0x0068E380, 0x0068E384 (declared in the lab test with Scene::global). Raw dword copies (no float conversion).
// Verified in the function lab (tests/lab/ZWaypointCover_vf131.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZWaypointCover_vf131(void* /*self*/, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::gset<uint32_t>(0x0068E380, a);
    h2::gset<uint32_t>(0x0068E384, b);
    return a;
}

} // namespace h2::impl
