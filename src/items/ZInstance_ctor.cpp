// ZInstance constructor -- 0x004422E0 -- run the ZGROUP base constructor 0x0043EFB0 on this, then clear the field at +0x5C and install the ZInstance vtable 0x00641F38.
//
//   ZInstance* __thiscall ZInstance_ctor(ZInstance* this, uint32_t a0, uint32_t a1, uint32_t a2);     // RET 12; EAX = this
//
// 0x0043EFB0(this, a0, a1, a2)           (__thiscall, 3 stack args, RET 12; the original pushes them reversed, a0 ends up first; the result is ignored)
// this[+0x5C] = 0                        (written AFTER the base constructor)
// this[+0]    = 0x00641F38               (the vtable pointer, also written after the base constructor)
// return this;                           (mov eax, esi: EAX is always the object pointer, not the base constructor's result)
//
// Verified in the function lab (tests/lab/ZInstance_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZInstance_ctor(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2) {
    h2::callThis<void>(0x0043EFB0, self, a0, a1, a2);
    h2::wr<uint32_t>(self, 0x5C, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x00641F38u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
