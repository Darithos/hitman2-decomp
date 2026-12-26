// ZInstance vtable slot 111 -- 0x00442370 -- copy-from-other: run the ZGROUP base method, then copy other[+0x5C] to this[+0x5C] when other's virtual method 115 says yes.
//
//   uint32_t __thiscall ZInstance_vf111(ZInstance* this, ZInstance* other);          // RET 4; EAX = the FULL EAX of other->vf115(0x001000EA), junk upper bits included
//
// 0x0043F960(this, other)                (__thiscall, one stack arg, RET 4 via a tail jump; result ignored)
// r = other->vf115(0x001000EA)           (vtable of `other` is read AFTER the base call; `call [eax+0x1CC]`)
// if ((r & 0xFF) != 0) this[+0x5C] = other[+0x5C]      (`test al, al`; the field is read AFTER the virtual call)
// return r;                              (nothing writes EAX after the virtual call, so the callers see its whole EAX; a uint32_t, never a bool)
//
// Verified in the function lab (tests/lab/ZInstance_vf111.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZInstance_vf111(void* self, void* /*edx*/, void* other) {
    h2::callThis<void>(0x0043F960, self, other);
    const uint32_t r = h2::vcall<uint32_t>(other, 0x1CC / 4, 0x001000EAu);
    if ((r & 0xFFu) != 0u) h2::wr<uint32_t>(self, 0x5C, h2::rd<uint32_t>(other, 0x5C));
    return r;
}

} // namespace h2::impl
