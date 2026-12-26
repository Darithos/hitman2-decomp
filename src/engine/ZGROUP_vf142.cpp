// ZGROUP::vf142 -- 0x004410C0 -- forward the argument and the constant 0x800 to vf169.
//
//   uint32_t __thiscall ZGROUP_vf142(ZGROUP* this, uint32_t a);                                       // RET 4; RETURNS the vf169 result (EAX passes straight through; callers use it)
//
// return this.vf169(a, 0x800);
// Verified in the function lab (tests/lab/ZGROUP_vf142.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf142(void* self, void* /*edx*/, uint32_t a) {
    return h2::vcall<uint32_t>(self, 169, a, 0x800u);
}

} // namespace h2::impl
