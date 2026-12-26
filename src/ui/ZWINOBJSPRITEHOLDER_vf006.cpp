// ZWINOBJSPRITEHOLDER_vf006 -- 0x005ADFF0 -- returns the dword at this+0x18 (unaligned allowed).
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf006(void* this);   // RET
//
// EAX at the RET: the whole EAX is written (`mov eax,[ecx+0x18]`): the loaded dword.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf006.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf006(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x18);
}

} // namespace h2::impl
