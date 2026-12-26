// ZLNKOBJ_vf167 -- 0x0047C610 -- returns the dword at this+0x5C (`mov eax,[ecx+0x5C]; ret`).
//
//   uint32_t __thiscall ZLNKOBJ_vf167(void* this);   // RET
//   EAX = this->0x5C
// Verified in the function lab (tests/lab/ZLNKOBJ_vf167.cpp), full EAX and ESP balance of the `RET` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZLNKOBJ_vf167(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x5C);
}

} // namespace h2::impl
