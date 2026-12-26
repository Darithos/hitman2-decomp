// ZWINDOWS_vf192 -- 0x004BE990 -- returns the dword at this+0x6C (`mov eax,[ecx+0x6C]; ret`).
//
//   uint32_t __thiscall ZWINDOWS_vf192(void* this);   // RET
//   EAX = this->0x6C
// Verified in the function lab (tests/lab/ZWINDOWS_vf192.cpp), full EAX and ESP balance of the `RET` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZWINDOWS_vf192(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x6C);
}

} // namespace h2::impl
