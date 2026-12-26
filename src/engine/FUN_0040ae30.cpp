// FUN_0040ae30 -- 0x0040AE30 -- actions.cpp: constructor of an action node: clears the node's lists and flags, installs the vtable 0x0063B834, runs 0x0040B360 for the key a1 and then applies the settings record a2.
//   this: [+0] = 0x0063B834 (vtable), [+4] = 0, [+8] = this, [+0xC] = 0, [+0x10] = 0, dwords +0x2D / +0x31 / +0x35 / +0x39 / +0x3D = 0, byte [+0x42] &= 0xFD;   0x0040B360(this, a1) (thiscall, 1 arg, RET 4);
//   if ([a2]) [this+0xC] = [a2];
//   if ([a2+8] == 0 && [a2+0xC] == 0 && [a2+0x10] == 0 && [a2+0x14] == 0) { byte [this+0x42] |= 4;  return this }
//   byte [this+0x42] &= 0xFB;   if ([a2+0x18] & 1) byte [this+0x4D] = 1;   byte [this+0x42] = ([a2+0x18] & 4) ? (b | 8) : (b & 0xF7);   [this+0x45] = [a2+4];
//   if (p = [a2+0x10]) 0x0040B2A0(this, p, 1);   if (p = [a2+0x14]) 0x0040B2A0(this, p, 0);   if (p = [a2+8]) 0x0040B7C0(this, p, 1);   if (p = [a2+0xC]) 0x0040B7C0(this, p, 0)      (thiscall, 2 args, RET 8)
//   return this
//
//   uint32_t __thiscall FUN_0040ae30(void* this, uint32_t a1, const void* a2);   // RET 8
//   EAX AT THE RET: this (`mov eax,esi`) on every path. (The original's first store [this+8] = this+4 is overwritten by [this+8] = this before anything can observe it.)
//   No globals. Direct calls 0x0040B360 / 0x0040B2A0 / 0x0040B7C0 via h2::callThis (callees read ECX first; the original's EDX is not live across them).
// Verified in the function lab (tests/lab/FUN_0040ae30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_0040ae30(void* self, void* /*edx*/, uint32_t a1, const void* a2) {
    h2::wr<uint32_t>(self, 0x04, 0);
    h2::wr<uint32_t>(self, 0x0C, 0);
    h2::wr<uint32_t>(self, 0x10, 0);
    h2::wr<uint32_t>(self, 0x2D, 0);
    h2::wr<uint32_t>(self, 0x31, 0);
    h2::wr<uint32_t>(self, 0x35, 0);
    h2::wr<uint32_t>(self, 0x39, 0);
    h2::wr<uint32_t>(self, 0x3D, 0);
    const uint8_t b0 = static_cast<uint8_t>(h2::rd<uint8_t>(self, 0x42) & 0xFD);
    h2::wr<uint32_t>(self, 0x00, 0x0063B834u);
    h2::wr<uint32_t>(self, 0x08, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self)));
    h2::wr<uint8_t>(self, 0x42, b0);
    h2::callThis<uint32_t>(0x0040B360, self, a1);
    const uint32_t k = h2::rd<uint32_t>(a2, 0x00);
    if (k != 0) h2::wr<uint32_t>(self, 0x0C, k);
    if (h2::rd<uint32_t>(a2, 0x08) == 0 && h2::rd<uint32_t>(a2, 0x0C) == 0 && h2::rd<uint32_t>(a2, 0x10) == 0 && h2::rd<uint32_t>(a2, 0x14) == 0) {
        h2::wr<uint8_t>(self, 0x42, static_cast<uint8_t>(h2::rd<uint8_t>(self, 0x42) | 0x04));
        return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    }
    const uint8_t dl = static_cast<uint8_t>(h2::rd<uint8_t>(self, 0x42) & 0xFB);
    h2::wr<uint8_t>(self, 0x42, dl);
    uint8_t al = dl;
    const uint8_t fl = h2::rd<uint8_t>(a2, 0x18);
    if ((fl & 1) != 0) h2::wr<uint8_t>(self, 0x4D, 1);
    if ((fl & 4) != 0) al = static_cast<uint8_t>(al | 0x08); else al = static_cast<uint8_t>(al & 0xF7);
    h2::wr<uint8_t>(self, 0x42, al);
    h2::wr<uint32_t>(self, 0x45, h2::rd<uint32_t>(a2, 0x04));
    uint32_t p = h2::rd<uint32_t>(a2, 0x10);
    if (p != 0) h2::callThis<uint32_t>(0x0040B2A0, self, p, 1u);
    p = h2::rd<uint32_t>(a2, 0x14);
    if (p != 0) h2::callThis<uint32_t>(0x0040B2A0, self, p, 0u);
    p = h2::rd<uint32_t>(a2, 0x08);
    if (p != 0) h2::callThis<uint32_t>(0x0040B7C0, self, p, 1u);
    p = h2::rd<uint32_t>(a2, 0x0C);
    if (p != 0) h2::callThis<uint32_t>(0x0040B7C0, self, p, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
