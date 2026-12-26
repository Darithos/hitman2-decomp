// ZWINDOWS_vf181 -- 0x004BE980 -- returns the dword at this+0x64 (`mov eax,[ecx+0x64]; ret`).
//
//   uint32_t __thiscall ZWINDOWS_vf181(void* this);   // RET
//   EAX = this->0x64
// Verified in the function lab (tests/lab/ZWINDOWS_vf181.cpp), full EAX and ESP balance of the `RET` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZWINDOWS_vf181(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x64);
}

} // namespace h2::impl
