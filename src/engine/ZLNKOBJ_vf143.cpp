// ZLNKOBJ vtable slot 143 -- 0x0047D530 -- exchange the dword at +0x252 of the object that +0x6C points to; the previous value is returned.
// 
//   uint32_t __thiscall ZLNKOBJ_vf143(ZLNKOBJ* this, uint32_t value);        // RET 4
// 
// Same value -> nothing is stored (returns `value`, which equals the old one); otherwise the new value is stored and the old one returned.
//
// Verified in the function lab (tests/lab/ZLNKOBJ_vf143.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf143(void* self, void* /*edx*/, uint32_t value) {
    void* target = rdp(self, 0x6C);
    const uint32_t old = rd<uint32_t>(target, 0x252);
    if (old == value) return value;
    wr<uint32_t>(target, 0x252, value);
    return old;
}

} // namespace h2::impl
