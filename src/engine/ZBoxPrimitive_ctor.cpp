// ZBoxPrimitive_ctor -- 0x0044BC10 -- constructor of a ZBoxPrimitive: runs the ZSTDOBJ base constructor, installs the vtable, sets the three box extents to 10.0f and calls
// 0x005BAA20 on the object stored at this+8 with the argument 0.
//
//   void* __thiscall ZBoxPrimitive_ctor(ZBoxPrimitive* this, uint32_t a1, uint32_t a2, uint32_t a3);      // RET 12; EAX = this (MOV EAX,ESI before the single RET)
//
// 0x00455100(this, a1, a2, a3)                    (__thiscall, RET 12; ZSTDOBJ ctor, result ignored)
// [this+0x00] = 0x00644E18 (vtable)
// [this+0x18] = [this+0x1C] = [this+0x20] = 0x41200000 (10.0f, raw bits: loaded with MOV, not FLD)
// 0x005BAA20([this+8], 0)                          (__thiscall, RET 4; ECX is RE-READ from this+8 after the base constructor ran; result ignored)
// return this
// The MSVC 6 C++ exception frame of the original (push -1 / handler / fs:[0]) is NOT reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZBoxPrimitive_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBoxPrimitive_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x00644E18u);
    wr<uint32_t>(self, 0x18, 0x41200000u);
    wr<uint32_t>(self, 0x1C, 0x41200000u);
    wr<uint32_t>(self, 0x20, 0x41200000u);
    h2::callThis<uint32_t>(0x005BAA20, rdp(self, 0x08), 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
