// ZActionChamberItem_ZActionChamberItem -- 0x00485C10 -- constructor of ZActionChamberItem: stores its nine arguments, clears two fields and sets the vtable.
//
//   ZActionChamberItem* __thiscall ZActionChamberItem(void* this, a1..a9);   // RET 0x24 (9 stack dwords); EAX = this
//   [+0x04]=a1 [+0x08]=a2 [+0x0C]=a3 [+0x10]=a4 [+0x14]=a5 [+0x18]=a7 [+0x1C]=a6 [+0x20]=a8 [+0x24]=a9 (a6/a7 stored swapped) [+0x28]=0 [+0x2C]=0 [+0x00]=0x0064B460 (vtable)
//
// Fully written in C++. EAX is `this` in full. Verified in the function lab (tests/lab/ZActionChamberItem_ZActionChamberItem.cpp).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActionChamberItem_ZActionChamberItem(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8, uint32_t a9) {
    h2::wr<uint32_t>(self, 0x04, a1);
    h2::wr<uint32_t>(self, 0x0C, a3);
    h2::wr<uint32_t>(self, 0x08, a2);
    h2::wr<uint32_t>(self, 0x14, a5);
    h2::wr<uint32_t>(self, 0x10, a4);
    h2::wr<uint32_t>(self, 0x1C, a6);
    h2::wr<uint32_t>(self, 0x18, a7);
    h2::wr<uint32_t>(self, 0x24, a9);
    h2::wr<uint32_t>(self, 0x20, a8);
    h2::wr<uint32_t>(self, 0x28, 0u);
    h2::wr<uint32_t>(self, 0x2C, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x0064B460u);
    return (uint32_t)(uintptr_t)self;
}

} // namespace h2::impl
