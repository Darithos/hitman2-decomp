// FUN_00458720 -- 0x00458720 -- constructor of a ZMovement-family class: runs the base constructor 0x00457BA0, constructs three embedded ZAnimDefsList members (+0x20, +0x94, +0x108) with 0x00457860,
// sets the vtable and clears this+0x1C.
//
//   void* __thiscall FUN_00458720(void* this, uint32_t a1, uint32_t a2);   // RET 8 (0x00457BA0 is RET 8 and receives both); EAX = this
//   0x00457BA0(this, a1, a2) ; 0x00457860(this+0x20) ; 0x00457860(this+0x94) ; 0x00457860(this+0x108) ; [this] = 0x006466E8 ; [this+0x1C] = 0 ; return this
// (0x00457860: thiscall, plain RET, no stack arguments, result ignored.) Fully C++. Verified in tests/lab/FUN_00458720.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00458720(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x00457BA0, self, a1, a2);
    h2::callThis<uint32_t>(0x00457860, (uint8_t*)self + 0x20);
    h2::callThis<uint32_t>(0x00457860, (uint8_t*)self + 0x94);
    h2::callThis<uint32_t>(0x00457860, (uint8_t*)self + 0x108);
    h2::wr<uint32_t>(self, 0, 0x006466E8u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    return (uint32_t)(uintptr_t)self;
}

} // namespace h2::impl
