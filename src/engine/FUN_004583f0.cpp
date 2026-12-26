// FUN_004583f0 -- 0x004583F0 -- constructor of a ZMovement-family class: runs the base constructor 0x00457BA0, constructs three embedded members (+0xDC, +0x154, +0x1CC) with 0x00457A90 and sets the vtable.
//
//   void* __thiscall FUN_004583f0(void* this, uint32_t a1, uint32_t a2);   // RET 8 (no direct caller needed: the callee 0x00457BA0 has RET 8 and receives both); EAX = this
//   0x00457BA0(this, a1, a2) ; 0x00457A90(this+0xDC) ; 0x00457A90(this+0x154) ; 0x00457A90(this+0x1CC) ; [this] = 0x00646688 ; return this
// (0x00457BA0: thiscall RET 8; 0x00457A90: thiscall, plain RET, no stack arguments; their results are ignored.) Fully C++. Verified in tests/lab/FUN_004583f0.cpp.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004583f0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x00457BA0, self, a1, a2);
    h2::callThis<uint32_t>(0x00457A90, (uint8_t*)self + 0xDC);
    h2::callThis<uint32_t>(0x00457A90, (uint8_t*)self + 0x154);
    h2::callThis<uint32_t>(0x00457A90, (uint8_t*)self + 0x1CC);
    h2::wr<uint32_t>(self, 0, 0x00646688u);
    return (uint32_t)(uintptr_t)self;
}

} // namespace h2::impl
