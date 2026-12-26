// ZGROUP::vf143 -- 0x004410A0 -- forward the argument and the constant 2 to vf169 and return its result.
//
//   uint32_t __thiscall ZGROUP_vf143(ZGROUP* this, uint32_t a);                                       // RET 4; the vf169 result (EAX) is passed through
//
// return this.vf169(a, 2);
// Verified in the function lab (tests/lab/ZGROUP_vf143.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf143(void* self, void* /*edx*/, uint32_t a) {
    return h2::vcall<uint32_t>(self, 169, a, 2u);
}

} // namespace h2::impl
