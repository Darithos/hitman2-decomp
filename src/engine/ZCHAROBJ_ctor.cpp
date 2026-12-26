// ZCHAROBJ_ctor -- 0x004BB050 -- constructor of a ZCHAROBJ: runs the base constructor 0x004B9320, constructs the embedded ZString-like member at this+0xA0 with 0x005B2900, clears the
// fields at +0x98, +0x9C and +0x120, installs the vtable and sets +0x124 to 0x40.
//
//   void* __thiscall ZCHAROBJ_ctor(ZCHAROBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this (MOV EAX,ESI before the single RET)
//
// 0x004B9320(this, a1, a2, a3)                     (__thiscall, RET 12; base constructor, result ignored)
// 0x005B2900(this + 0xA0)                          (__thiscall, no stack args; result ignored)
// [this+0x9C] = 0; [this+0x98] = 0; [this+0x120] = 0; [this+0x00] = 0x0064F488 (vtable); [this+0x124] = 0x40
// return this
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZCHAROBJ_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCHAROBJ_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004B9320, self, a1, a2, a3);
    h2::callThis<uint32_t>(0x005B2900, static_cast<uint8_t*>(self) + 0xA0);
    wr<uint32_t>(self, 0x9C, 0u);
    wr<uint32_t>(self, 0x98, 0u);
    wr<uint32_t>(self, 0x120, 0u);
    wr<uint32_t>(self, 0x00, 0x0064F488u);
    wr<uint32_t>(self, 0x124, 0x40u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
