// ZTreeGroup_ctor -- 0x00455480 -- ZTreeGroup constructor: runs the ZGROUP base constructor, installs the ZTreeGroup vtable, clears the tree fields and runs 0x00456F30.
//
//   ZTreeGroup* __thiscall ZTreeGroup_ctor(ZTreeGroup* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. thiscall 0x0043EFB0(this, a1, a2, a3)       (ZGROUP ctor, RET 12; its result is ignored: the original ends with MOV EAX,ESI)
// 2. stores, in this order: [0x00]=0x00646278 (vtable)  [0x7B]=0  [0x71]=0  byte[0x5C]=0  byte[0x75]=0  byte[0x76]=0  [0x77]=0  [0x7F]=0xFFFFFFFF   (all unaligned dwords)
// 3. thiscall 0x00456F30(this)  (RET 0; clears the five dwords at this+0x5D..0x70); its result is ignored
// EAX AT THE RET: `mov eax,esi` -- the object pointer (single ret).
// The MSVC 6 exception frame of the original (push -1 / handler / fs:[0], try level stores) is not reproduced: it is not observable unless an exception propagates.
// Verified in the function lab (tests/lab/ZTreeGroup_ctor.cpp).
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043EFB0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x00646278u);
    wr<uint32_t>(self, 0x7B, 0u);
    wr<uint32_t>(self, 0x71, 0u);
    wr<uint8_t>(self, 0x5C, 0u);
    wr<uint8_t>(self, 0x75, 0u);
    wr<uint8_t>(self, 0x76, 0u);
    wr<uint32_t>(self, 0x77, 0u);
    wr<uint32_t>(self, 0x7F, 0xFFFFFFFFu);
    h2::callThis<uint32_t>(0x00456F30, self);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
