// FUN_0041a640 -- 0x0041A640 -- sysmemps2new.cpp: constructor-style initialiser of a record at `this`: vtable 0x0063C078 and a block of fields zeroed (a few set to 1).
//
//   uint32_t __thiscall FUN_0041a640(void* this);   // plain RET, no stack args, ECX read first; EAX = this (ECX copied to EAX at entry, EAX never changes)
//
//   [0]=0x63C078; [0x49]=[0x18]=[0x1C]=[0x45]=0; [0x3D]=[0x41]=0; [0x35]=[0x39]=0; [0x14]=0; byte[0x4E]=0; byte[0x4D]=1; [0x20]=[0x28]=0; [0x4]=[0x8]=[0xC]=[0x10]=0;
//   byte[0x30]=1; [0x2C]=0;           // dwords, unaligned offsets, written in the original's order
//
// Verified in the function lab (tests/lab/FUN_0041a640.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0041a640(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x00, 0x0063C078u);
    h2::wr<uint32_t>(self, 0x49, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint32_t>(self, 0x45, 0u);
    h2::wr<uint32_t>(self, 0x3D, 0u);
    h2::wr<uint32_t>(self, 0x41, 0u);
    h2::wr<uint32_t>(self, 0x35, 0u);
    h2::wr<uint32_t>(self, 0x39, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint8_t>(self, 0x4E, 0);
    h2::wr<uint8_t>(self, 0x4D, 1);
    h2::wr<uint32_t>(self, 0x20, 0u);
    h2::wr<uint32_t>(self, 0x28, 0u);
    h2::wr<uint32_t>(self, 0x04, 0u);
    h2::wr<uint32_t>(self, 0x08, 0u);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint8_t>(self, 0x30, 1);
    h2::wr<uint32_t>(self, 0x2C, 0u);
    return reinterpret_cast<uint32_t>(self);
}

} // namespace h2::impl
