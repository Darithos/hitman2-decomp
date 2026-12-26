// FUN_0040aab0 -- 0x0040AAB0 -- initialise a list node: this->0xC = arg, this->4 = this, clear the links/flags at +8, +0x11, +0x15, +0x19, +0x1A. Returns this+0x1A.
//
//   uint32_t __thiscall FUN_0040aab0(void* this, uint32_t arg);     // RET 4 (callers 0x0040A9A5 / 0x0040AA24: `push x ; mov ecx,esi ; call`)
//
//   [this+0xC] = arg ; [this+4] = this ; [this+0x11] = 0 ; [this+8] = 0 ; [this+0x15] = 0 ; (byte) [this+0x19] = 0 ;
//   if (this+0x1A != &arg) [this+0x1A] = 0 ;       // `&arg` is the address of the STACK ARGUMENT SLOT: a live object can never sit there, so the compare is always "different"
//   return this + 0x1A ;                           // EAX = `lea eax,[ecx+0x1A]` (full), the same on both paths
// The stack-slot compare cannot be reproduced from C++ (the argument lives in another frame) and cannot be true in the original either; the store is therefore unconditional.
// Verified in the function lab (tests/lab/FUN_0040aab0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040aab0(void* self, void* /*edx*/, uint32_t arg) {
    h2::wr<uint32_t>(self, 0x0C, arg);
    h2::wr<uint32_t>(self, 0x04, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    h2::wr<uint32_t>(self, 0x11, 0u);
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint32_t>(self, 0x15, 0u);
    h2::wr<uint8_t>(self, 0x19, 0u);
    h2::wr<uint32_t>(self, 0x1A, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x1Au;
}

} // namespace h2::impl
