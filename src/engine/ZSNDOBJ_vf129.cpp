// ZSNDOBJ vtable slot 129 -- 0x00454790 -- record a new value in the object at this->+0x18 together with the change from the previous one.
//
//   void* __thiscall ZSNDOBJ_vf129(ZSNDOBJ* this, uint32_t value);           // RET 4; RETURNS o (= this->+0x18), callers use EAX
//
// o = this->+0x18; o->+0x58 = value - o->+0x5C (32-bit); o->+0x5C = value; return o. Verified in the function lab (tests/lab/ZSNDOBJ_vf129.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZSNDOBJ_vf129(void* self, void* /*edx*/, uint32_t value) {
    void* o = rdp(self, 0x18);
    const uint32_t old = rd<uint32_t>(o, 0x5C);
    wr<uint32_t>(o, 0x58, value - old);
    wr<uint32_t>(o, 0x5C, value);
    return o;
}

} // namespace h2::impl
