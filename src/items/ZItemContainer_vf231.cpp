// ZItemContainer_vf231 -- 0x00479760 -- getter: returns the dword at this+0x110.
//
//   uint32_t __thiscall ZItemContainer_vf231(void* this);   // RET
//
// EAX at return: EAX = the dword at this+0x110 (full).
// Verified in the function lab (tests/lab/ZItemContainer_vf231.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;

uint32_t __fastcall ZItemContainer_vf231(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x110);
}

} // namespace h2::impl
