// ZLIGHT vtable slot 130 -- 0x00424C70 -- getter: the dword at this+0x18 (also slot 129 of ZWaypointAlarm and slot 130 of the other light classes).
//
//   uint32_t __thiscall ZLIGHT_vf130(ZLIGHT* this);        // plain RET; EAX = the dword at this+0x18 (the geometry flag word the light code ORs bits into)
//
// `mov eax,[ecx+0x18]; ret` -- nothing else is touched (ECX/EDX are not written by the original; the hook table marks it a leaf).
// Verified in the function lab (tests/lab/ZLIGHT_vf130.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIGHT_vf130(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x18);
}

} // namespace h2::impl
