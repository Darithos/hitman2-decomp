// FUN_004285d0 -- 0x004285D0 -- add an argument to the dword at this+4 (an offset into a base-geom pool; callers AllocBaseGeom 0x00427F5A, AllocBaseGeomsSpace 0x00427FE8/0x00427FFF,
// FUN_00428050 0x0042808A/0x0042809D).
//
//   uint32_t __thiscall FUN_004285d0(void* this, uint32_t a);      // RET 4; ECX = this (all callers load ECX = [x+0x14] first); EAX = [this+4] + a, all of EAX
//
// Callers push the result straight on (`push eax`), so the full EAX is the value. No branch, no call.
// Verified in the function lab (tests/lab/FUN_004285d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004285d0(void* self, void* /*edx*/, uint32_t a) {
    return h2::rd<uint32_t>(self, 4) + a;
}

} // namespace h2::impl
