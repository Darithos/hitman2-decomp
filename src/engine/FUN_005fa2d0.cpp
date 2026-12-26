// FUN_005fa2d0 -- 0x005FA2D0 -- constructor of a packed engine-database buffer object (enginedatabase.cpp): store the argument, clear flags, set the vtable, zero a 0x100A-dword buffer.
//
//   uint32_t __thiscall FUN_005fa2d0(void* this, uint32_t a1);       // RET 4; EAX = this (`mov eax,edx` with edx = ecx)
//
//   [this+0x08] = a1;
//   byte [this+0x66] = 0; byte [this+0x69] = 0; byte [this+0x68] = 0;
//   [this+0x5D] = 0; [this+0x4D] = 0; [this+0x49] = 0; [this+0x59] = 0; [this+0x55] = 0;
//   [this] = 0x006616D0 (vtable);  [this+0x61] = 1;
//   rep stosd: 0x100A dwords of 0 at this+0x6B (direction flag clear: ascending);
//   [this+0x21] = 0; [this+0x14] = 0; [this+0x18] = 0; [this+0x0C] = 1; [this+0x31] = 1;
//   return this;
// Verified in the function lab (tests/lab/FUN_005fa2d0.cpp; the string op `rep stosd` is replaced by a C++ loop of dword stores). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005fa2d0(void* self, void* /*edx*/, uint32_t a1) {
    h2::wr<uint32_t>(self, 0x08, a1);
    h2::wr<uint8_t>(self, 0x66, 0);
    h2::wr<uint8_t>(self, 0x69, 0);
    h2::wr<uint8_t>(self, 0x68, 0);
    h2::wr<uint32_t>(self, 0x5D, 0u);
    h2::wr<uint32_t>(self, 0x4D, 0u);
    h2::wr<uint32_t>(self, 0x49, 0u);
    h2::wr<uint32_t>(self, 0x59, 0u);
    h2::wr<uint32_t>(self, 0x55, 0u);
    h2::wr<uint32_t>(self, 0x00, 0x006616D0u);
    h2::wr<uint32_t>(self, 0x61, 1u);
    for (uint32_t i = 0; i < 0x100Au; ++i) h2::wr<uint32_t>(self, 0x6B + 4u * i, 0u);
    h2::wr<uint32_t>(self, 0x21, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x0C, 1u);
    h2::wr<uint32_t>(self, 0x31, 1u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
