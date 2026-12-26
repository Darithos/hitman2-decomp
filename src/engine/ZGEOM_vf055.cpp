// ZGEOM vtable slot 55 -- 0x0043D1D0 -- forward the four arguments, plus a constant 1, to 0x005BDE10 on the object at this->0x8.
//
//   uint32_t __thiscall ZGEOM_vf055(ZGEOM* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; EAX = the 0x005BDE10 result (last call, nothing after it)
//
// return 0x005BDE10(this->0x8, a1, a2, a3, a4, 1);                  // __thiscall callee, 5 stack arguments (RET 0x14); the original reads this->0x8 once, before the call
// The result of the callee stays in EAX at the RET, so it is returned in full (callers may read it).
// Verified in the function lab (tests/lab/ZGEOM_vf055.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf055(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    return h2::callThis<uint32_t>(0x005BDE10, rdp(self, 0x8), a1, a2, a3, a4, 1u);
}

} // namespace h2::impl
