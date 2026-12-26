// ZLNKOBJ_vf168 -- 0x0047C620 -- returns the dword at this+0x60 (`mov eax,[ecx+0x60]; ret`).
//
//   uint32_t __thiscall ZLNKOBJ_vf168(void* this);   // RET
//   EAX = this->0x60
// Verified in the function lab (tests/lab/ZLNKOBJ_vf168.cpp), full EAX and ESP balance of the `RET` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZLNKOBJ_vf168(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x60);
}

} // namespace h2::impl
