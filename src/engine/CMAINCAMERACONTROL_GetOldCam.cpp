// CMAINCAMERACONTROL_GetOldCam -- 0x004C70B0 -- getter: return the dword at this+0x9D (the previous camera).
//
//   uint32_t __thiscall CMAINCAMERACONTROL_GetOldCam(void* this);   // plain RET, no stack argument; EAX = [this+0x9D] (`mov eax,[ecx+0x9D]`, all of EAX)
//
// Verified in the function lab (tests/lab/CMAINCAMERACONTROL_GetOldCam.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall CMAINCAMERACONTROL_GetOldCam(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x9D);
}

} // namespace h2::impl
