// ZTTFONT_vf150 -- 0x004C3D40 -- returns the dword at [this->0x9C]+0xC (this->0x9C is a pointer, dereferenced unchecked).
//
//   uint32_t __thiscall ZTTFONT_vf150(void* this);   // RET
//
// EAX at the RET: the whole EAX is written (`mov eax,[ecx+0x9C] ; mov eax,[eax+0xC]`): the loaded dword.
// Verified in the function lab (tests/lab/ZTTFONT_vf150.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTTFONT_vf150(void* self, void* /*edx*/) {
    const void* p = rdp(self, 0x9C);
    return rd<uint32_t>(p, 0xC);
}

} // namespace h2::impl
