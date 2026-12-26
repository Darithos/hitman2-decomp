// ZTreeGroup_vf015 -- 0x004555E0 -- returns the constant 4.
//
//   uint32_t __thiscall ZTreeGroup_vf015(void* this);   // RET
//
// EAX at the RET: the whole EAX is written (`mov eax,4`): exactly 4.
// Verified in the function lab (tests/lab/ZTreeGroup_vf015.cpp). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf015(void* /*self*/, void* /*edx*/) {
    return 4u;
}

} // namespace h2::impl
