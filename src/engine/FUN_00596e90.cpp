// FUN_00596e90 -- 0x00596E90 -- vehicle.cpp: constructor of the move-along-path / vehicle helper object (vtable 0x0065E674 stored in [this]): fills the fields with their defaults (1.0f, 0, 4.0f, flags).
//
//   uint32_t __thiscall FUN_00596e90(void* this);   // plain RET, no stack argument; EAX = this (mov eax,ecx), in full
//
//   [0]=0x0065E674  [4]=0  [8..0x1C]=1.0f (six dwords)  [0x20]=1.0f  [0x24]=0  [0x28]=0  [0x2C]=1.0f  [0x34]=1 (byte)  [0x35]=0  [0x39]=0  [0x3D]=0  [0x45]=0  [0x4A]=1.0f  [0x4E]=0 (byte)
//   [0x4F]=0  [0x53]=0  [0x5B]=1.0f  [0x5F]=1.0f  [0x67]=4.0f     (all dwords unless noted; several unaligned)
// No calls, no globals. Verified in tests/lab/FUN_00596e90.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00596e90(void* self, void* /*edx*/) {
    const uint32_t one = 0x3F800000u;   // 1.0f
    h2::wr<uint32_t>(self, 0x00, 0x0065E674u);
    h2::wr<uint32_t>(self, 0x04, 0u);
    h2::wr<uint32_t>(self, 0x4A, one);
    h2::wr<uint32_t>(self, 0x20, one);
    h2::wr<uint32_t>(self, 0x67, 0x40800000u);   // 4.0f
    h2::wr<uint32_t>(self, 0x35, 0u);
    h2::wr<uint32_t>(self, 0x39, 0u);
    h2::wr<uint32_t>(self, 0x4F, 0u);
    h2::wr<uint32_t>(self, 0x53, 0u);
    h2::wr<uint32_t>(self, 0x45, 0u);
    h2::wr<uint32_t>(self, 0x3D, 0u);
    h2::wr<uint8_t>(self, 0x34, 1u);
    h2::wr<uint8_t>(self, 0x4E, 0u);
    h2::wr<uint32_t>(self, 0x24, 0u);
    h2::wr<uint32_t>(self, 0x28, 0u);
    h2::wr<uint32_t>(self, 0x2C, one);
    h2::wr<uint32_t>(self, 0x5F, one);
    h2::wr<uint32_t>(self, 0x5B, one);
    h2::wr<uint32_t>(self, 0x08, one);
    h2::wr<uint32_t>(self, 0x0C, one);
    h2::wr<uint32_t>(self, 0x10, one);
    h2::wr<uint32_t>(self, 0x14, one);
    h2::wr<uint32_t>(self, 0x18, one);
    h2::wr<uint32_t>(self, 0x1C, one);
    return reinterpret_cast<uint32_t>(self);
}

} // namespace h2::impl
