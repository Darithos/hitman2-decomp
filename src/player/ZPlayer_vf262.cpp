// ZPlayer_vf262 -- 0x0045B800 -- flag test: bit 0 of the dword at this+0x440.
//
//   uint32_t __thiscall ZPlayer_vf262(void* this);                       // RET; EAX = *(uint32_t*)(this+0x440) & 1
//
// EAX at the RET: mov eax,[ecx+0x440] ; and eax,1  -> all 32 bits defined, exactly 0 or 1 (so uint32_t, not bool).
// Verified in the function lab (tests/lab/ZPlayer_vf262.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf262(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x440) & 1u;
}

} // namespace h2::impl
