// ZTreeGroup_vf190 -- 0x00456500 -- returns the dword at this+0x71 (unaligned allowed).
//
//   uint32_t __thiscall ZTreeGroup_vf190(void* this);   // RET
//
// EAX at the RET: the whole EAX is written (`mov eax,[ecx+0x71]`): the loaded dword.
// Verified in the function lab (tests/lab/ZTreeGroup_vf190.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf190(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x71);
}

} // namespace h2::impl
