// ZLNKOBJ_vf175 -- 0x0045B6F0 -- getter: return the dword at this+0x58 (unaligned field).
//
//   uint32_t __thiscall ZLNKOBJ_vf175(void* this);                       // RET; EAX = *(uint32_t*)(this+0x58)
//
// EAX at the RET: the loaded dword, all 32 bits (mov eax,[ecx+0x58]). Nothing else is read or written.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf175.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf175(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x58);
}

} // namespace h2::impl
