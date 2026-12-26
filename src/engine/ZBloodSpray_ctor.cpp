// ZBloodSpray constructor -- 0x0042DE70 -- run the base constructor 0x0042CEE0 with the same three arguments, then clear fields and set the ZBloodSpray vtable.
//
//   ZBloodSpray* __thiscall ZBloodSpray_ctor(ZBloodSpray* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x0042CEE0(this, a1, a2, a3)        (__thiscall, RET 12; the arguments are passed through unchanged and in the same order; its result is ignored)
// this->0x24 = 0
// 4 times (p = this + 0x38, then +0x20 each time): p[0] = 0, p[4] = 0     i.e. the dwords at +0x38,+0x3C, +0x58,+0x5C, +0x78,+0x7C, +0x98,+0x9C
// this->0x00 = 0x0063FCD0             (vtable of ZBloodSpray)
// All stores come AFTER the base constructor call. EAX = this (`mov eax,esi`); the callee result does not reach EAX.
// Verified in the function lab (tests/lab/ZBloodSpray_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZBloodSpray_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0042CEE0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x24, 0u);
    for (uintptr_t off = 0x38; off < 0x38 + 4 * 0x20; off += 0x20) {
        wr<uint32_t>(self, off, 0u);
        wr<uint32_t>(self, off + 4, 0u);
    }
    wr<uint32_t>(self, 0x00, 0x0063FCD0u);
    return self;
}

} // namespace h2::impl
