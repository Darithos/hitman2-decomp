// ZWINOBJSPRITEHOLDER_vf007 -- 0x005AE000 -- returns the dword at this+0xC (unaligned allowed).
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf007(void* this);   // RET
//
// EAX at the RET: the whole EAX is written (`mov eax,[ecx+0xC]`): the loaded dword.
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf007.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf007(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0xC);
}

} // namespace h2::impl
