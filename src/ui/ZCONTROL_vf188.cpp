// ZCONTROL_vf188 -- 0x004BFBD0 -- returns the dword at this+0x68 (`mov eax,[ecx+0x68]; ret`).
//
//   uint32_t __thiscall ZCONTROL_vf188(void* this);   // RET
//   EAX = this->0x68
// Verified in the function lab (tests/lab/ZCONTROL_vf188.cpp), full EAX and ESP balance of the `RET` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZCONTROL_vf188(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x68);
}

} // namespace h2::impl
