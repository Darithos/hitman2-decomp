// ZLNKOBJ vtable slot 156 -- 0x0047E910 -- forwarder: hand its three arguments (in order) and `this` to the helper object at this+0x6C.
//
//   uint32_t __thiscall ZLNKOBJ_vf156(ZLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; RETURNS the 0x006139B0 result (EAX untouched afterwards)
//
// return callThis(0x006139B0, this->+0x6C, a1, a2, a3, this);        // 0x006139B0 is __thiscall, RET 0x10 (4 stack arguments)
// EAX AT THE RET: the original does nothing after the call, so EAX is the callee's result in full, passed through untouched.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf156.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf156(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    return h2::callThis<uint32_t>(0x006139B0, rdp(self, 0x6C), a1, a2, a3, self);
}

} // namespace h2::impl
