// FUN_005cca20 -- 0x005CCA20 -- constructor of the red-black tree container (vtable 0x0065F6C8): empty tree with an embedded sentinel node at this+0xC.
//
//   void* __thiscall FUN_005cca20(void* this);           // plain RET, no stack argument (callers 0x005B95CE, 0x005B95DF in FUN_005b95c0: `mov ecx,.. ; call`); ECX read first
//
//   [this+0x00] = 0x0065F6C8 (vtable)   [this+0x1C] (byte) = 0   [this+0x18] = 0   [this+0x10] = 0   [this+0x14] = 0
//   [this+0x0C] = 0 (the sentinel's first dword)   [this+0x08] = this+0xC (nil)   [this+0x04] = this+0xC (root = nil)
//   return this ;
// EAX AT THE RET: `mov eax,ecx` at the top, never changed: EAX = this, in full.
// Verified in the function lab (tests/lab/FUN_005cca20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005cca20(void* self, void* /*edx*/) {
    const uint32_t nil = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0xCu;
    h2::wr<uint32_t>(self, 0x00, 0x0065F6C8u);
    h2::wr<uint8_t>(self, 0x1C, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint32_t>(self, 0x08, nil);
    h2::wr<uint32_t>(self, 0x04, nil);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
