// ZCAMERA vtable slot 111 -- 0x00430450 -- copy another camera's state into this one (dwords +0x16D..+0x17D, +0x58, +0x5C, +0x68, +0x2C..+0x34, +0x1C, +0x48, +0x44, +0x60, +0x64, +0x6C, +0x70,
// byte +0x16C), then tail-jump to 0x0043C870 with (this, other).
//
//   uint32_t __thiscall ZCAMERA_vf111(ZCAMERA* this, const ZCAMERA* other);      // RET 4 (the callee's); EAX = the 0x0043C870 result
//
// The copies are unaligned dword loads/stores in this exact order (read other.x, store this.x, read other.y ...): it matters when the objects overlap.
//   0x0043C870(this, other) = `mov eax,[ecx] ; jmp [eax+0x4C]` = vtable slot 19 of this (0x0043BEA0 in all four classes that use this vf111: RET 4; it starts with `mov eax,[esi]`,
//   so the EAX at the jump (= other) is dead). The function returns the callee's EAX.
// Verified in the function lab (tests/lab/ZCAMERA_vf111.cpp), including partly overlapping this/other buffers.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCAMERA_vf111(void* self, void* /*edx*/, const void* other) {
    wr<uint32_t>(self, 0x16D, rd<uint32_t>(other, 0x16D));
    wr<uint32_t>(self, 0x171, rd<uint32_t>(other, 0x171));
    wr<uint32_t>(self, 0x175, rd<uint32_t>(other, 0x175));
    wr<uint32_t>(self, 0x179, rd<uint32_t>(other, 0x179));
    wr<uint32_t>(self, 0x17D, rd<uint32_t>(other, 0x17D));
    wr<uint32_t>(self, 0x58, rd<uint32_t>(other, 0x58));
    wr<uint32_t>(self, 0x5C, rd<uint32_t>(other, 0x5C));
    wr<uint32_t>(self, 0x68, rd<uint32_t>(other, 0x68));
    wr<uint32_t>(self, 0x2C, rd<uint32_t>(other, 0x2C));
    wr<uint32_t>(self, 0x30, rd<uint32_t>(other, 0x30));
    wr<uint32_t>(self, 0x34, rd<uint32_t>(other, 0x34));
    wr<uint32_t>(self, 0x1C, rd<uint32_t>(other, 0x1C));
    wr<uint32_t>(self, 0x48, rd<uint32_t>(other, 0x48));
    wr<uint32_t>(self, 0x44, rd<uint32_t>(other, 0x44));
    wr<uint32_t>(self, 0x60, rd<uint32_t>(other, 0x60));
    wr<uint32_t>(self, 0x64, rd<uint32_t>(other, 0x64));
    wr<uint32_t>(self, 0x6C, rd<uint32_t>(other, 0x6C));
    wr<uint32_t>(self, 0x70, rd<uint32_t>(other, 0x70));
    wr<uint8_t>(self, 0x16C, rd<uint8_t>(other, 0x16C));
    return h2::callThis<uint32_t>(0x0043C870, self, other);
}

} // namespace h2::impl
