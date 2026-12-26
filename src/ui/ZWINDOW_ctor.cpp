// ZWINDOW constructor -- 0x004C3F40 -- run the base-class constructor 0x004B9010 (ZWINGROUP) on this with the three arguments, then set the ZWINDOW vtable and clear this+0x60.
//
//   ZWINDOW* __thiscall ZWINDOW_ctor(ZWINDOW* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 0x004B9010(this, a1, a2, a3)           (__thiscall, RET 12 = three stack dwords; its result is ignored, `mov eax, esi` overwrites EAX)
// this->0x00 = 0x00652108                (vtable; stored AFTER the base constructor, which sets its own vtable)
// this->0x60 = 0                         (also after the call)
// The original loads a3 and a1 into registers first and a2 later, but nothing between the loads and the pushes can change them; the pushes are a3, a2, a1.
// Verified in the function lab (tests/lab/ZWINDOW_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINDOW_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004B9010, self, a1, a2, a3);
    wr<uint32_t>(self, 0x00, 0x00652108u);
    wr<uint32_t>(self, 0x60, 0u);
    return self;
}

} // namespace h2::impl
