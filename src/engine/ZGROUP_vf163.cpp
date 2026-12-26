// ZGROUP_vf163 -- 0x004405E0 -- getter: returns the dword at this+0x30.
//
//   uint32_t __thiscall ZGROUP_vf163(void* this);   // RET
//
// EAX at return: EAX = the dword at this+0x30 (full).
// Verified in the function lab (tests/lab/ZGROUP_vf163.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZGROUP_vf163(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x30);
}

} // namespace h2::impl
