// ZPlayer_vf358 -- 0x0045B7F0 -- getter: return the dword at this+0x440 (unaligned field).
//
//   uint32_t __thiscall ZPlayer_vf358(void* this);                       // RET; EAX = *(uint32_t*)(this+0x440)
//
// EAX at the RET: the loaded dword, all 32 bits (mov eax,[ecx+0x440]). Nothing else is read or written.
// Verified in the function lab (tests/lab/ZPlayer_vf358.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf358(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x440);
}

} // namespace h2::impl
