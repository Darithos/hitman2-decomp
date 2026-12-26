// ZLIGHT_vf015 -- 0x00442DB0 -- constant: always returns 1 (the original is `mov eax,1 ; ret`; `this` is not used).
//
//   uint32_t __thiscall ZLIGHT_vf015(void* this);                       // RET; EAX = 1 exactly (all 32 bits)
//
// Verified in the function lab (tests/lab/ZLIGHT_vf015.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIGHT_vf015(void* /*self*/, void* /*edx*/) {
    return 1u;
}

} // namespace h2::impl
