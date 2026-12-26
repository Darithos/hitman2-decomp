// ZItemTemplateContainer_vf193 -- 0x00478B40 -- returns the dword at this+0x7C (`mov eax,[ecx+0x7C]; ret`).
//
//   uint32_t __thiscall ZItemTemplateContainer_vf193(void* this);   // RET
//   EAX = this->0x7C
// Verified in the function lab (tests/lab/ZItemTemplateContainer_vf193.cpp), full EAX and ESP balance of the `RET` compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateContainer_vf193(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x7C);
}

} // namespace h2::impl
