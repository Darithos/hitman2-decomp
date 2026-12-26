// ZSNDOBJ::vf133 -- 0x00454780 -- returns the dword at (*(this+0x18))+0x5C.
//
//   uint32_t __thiscall ZSNDOBJ_vf133(ZSNDOBJ* this);                // RET (no stack arguments)
//
// EAX at the RET: the second loaded dword (mov eax,[ecx+0x18] ; mov eax,[eax+0x5C]): ALL of EAX is written.
// Verified in the function lab (tests/lab/ZSNDOBJ_vf133.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZSNDOBJ_vf133(void* self, void* /*edx*/) {
    const void* inner = h2::rdp(self, 0x18);
    return h2::rd<uint32_t>(inner, 0x5C);
}

} // namespace h2::impl
