// ZActionReloadItem_ZActionReloadItem -- 0x00485760 -- constructor of ZActionReloadItem: stores its eight arguments, clears two fields and sets the vtable.
//
//   ZActionReloadItem* __thiscall ZActionReloadItem(void* this, a1..a8);   // RET 0x20 (8 stack dwords); EAX = this
//   [+0x04]=a1 [+0x08]=a2 [+0x0C]=a3 [+0x10]=a4 [+0x14]=a5 [+0x18]=a7 [+0x1C]=a6 [+0x20]=a8 (a6/a7 are stored swapped) [+0x24]=0 [+0x28]=0 [+0x00]=0x0064B430 (vtable)
//
// Fully written in C++ (no naked part). EAX is `this` in full. Verified in the function lab (tests/lab/ZActionReloadItem_ZActionReloadItem.cpp).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActionReloadItem_ZActionReloadItem(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6, uint32_t a7, uint32_t a8) {
    h2::wr<uint32_t>(self, 0x04, a1);
    h2::wr<uint32_t>(self, 0x08, a2);
    h2::wr<uint32_t>(self, 0x0C, a3);
    h2::wr<uint32_t>(self, 0x10, a4);
    h2::wr<uint32_t>(self, 0x14, a5);
    h2::wr<uint32_t>(self, 0x18, a7);
    h2::wr<uint32_t>(self, 0x1C, a6);
    h2::wr<uint32_t>(self, 0x20, a8);
    h2::wr<uint32_t>(self, 0x24, 0u);
    h2::wr<uint32_t>(self, 0x28, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x0064B430u);
    return (uint32_t)(uintptr_t)self;
}

} // namespace h2::impl
