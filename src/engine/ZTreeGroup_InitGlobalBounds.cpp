// ZTreeGroup_InitGlobalBounds -- 0x00456F30 -- zero the five dwords of the global bounds block at +0x5D.
//
//   uint32_t __thiscall ZTreeGroup_InitGlobalBounds(void* this);        // plain RET, no stack argument; EAX = this + 0x5D (`lea eax,[ecx+0x5d]`, the last write to EAX)
//
//   for (i = 0; i < 5; ++i) [this + 0x5D + 4*i] = 0;                     // unaligned dword stores in ascending order
//   return this + 0x5D;
//
// Only caller 0x004554DA (ZTreeGroup ctor): `call`, result ignored there; the convention (ECX = this, no stack argument) is from the asm.
// Verified in the function lab (tests/lab/ZTreeGroup_InitGlobalBounds.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZTreeGroup_InitGlobalBounds(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x5D, 0u);
    h2::wr<uint32_t>(self, 0x61, 0u);
    h2::wr<uint32_t>(self, 0x65, 0u);
    h2::wr<uint32_t>(self, 0x69, 0u);
    h2::wr<uint32_t>(self, 0x6D, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)) + 0x5Du;
}

} // namespace h2::impl
