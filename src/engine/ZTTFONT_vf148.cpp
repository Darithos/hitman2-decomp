// ZTTFONT::vf148 -- 0x004C3B40 -- returns the dword at (*(this+0x9C))+0x14.
//
//   uint32_t __thiscall ZTTFONT_vf148(ZTTFONT* this);                // RET (no stack arguments)
//
// EAX at the RET: the second loaded dword (mov eax,[ecx+0x9C] ; mov eax,[eax+0x14]): ALL of EAX is written.
// Verified in the function lab (tests/lab/ZTTFONT_vf148.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZTTFONT_vf148(void* self, void* /*edx*/) {
    const void* inner = h2::rdp(self, 0x9C);
    return h2::rd<uint32_t>(inner, 0x14);
}

} // namespace h2::impl
