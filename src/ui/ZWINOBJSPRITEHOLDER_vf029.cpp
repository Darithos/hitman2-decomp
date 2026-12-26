// ZWINOBJSPRITEHOLDER_vf029 -- 0x0041BD50 -- returns the dword at this+0xA0C (unaligned allowed).
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf029(void* this);   // RET
//
// EAX at the RET: the whole EAX is written (`mov eax,[ecx+0xA0C]`): the loaded dword.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf029.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf029(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0xA0C);
}

} // namespace h2::impl
