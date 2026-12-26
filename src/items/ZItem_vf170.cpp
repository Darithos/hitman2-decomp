// ZItem_vf170 -- 0x00473470 -- getter: returns the dword at this+0x5C.
//
//   uint32_t __thiscall ZItem_vf170(void* this);   // RET
//
// EAX at return: EAX = the dword at this+0x5C (full).
// Verified in the function lab (tests/lab/ZItem_vf170.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItem_vf170(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x5C);
}

} // namespace h2::impl
