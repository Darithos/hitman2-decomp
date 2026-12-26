// ZLNKWHANDS_vf273 -- 0x0045B720 -- getter: return the dword at this+0x40F (unaligned field).
//
//   uint32_t __thiscall ZLNKWHANDS_vf273(void* this);                       // RET; EAX = *(uint32_t*)(this+0x40F)
//
// EAX at the RET: the loaded dword, all 32 bits (mov eax,[ecx+0x40F]). Nothing else is read or written.
// Verified in the function lab (tests/lab/ZLNKWHANDS_vf273.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKWHANDS_vf273(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x40F);
}

} // namespace h2::impl
