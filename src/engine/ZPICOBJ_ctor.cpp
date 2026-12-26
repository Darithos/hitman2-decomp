// ZPICOBJ constructor -- 0x0044B480 -- runs the base-class constructor 0x00455100 (ZSTDOBJ_ctor) with the same three arguments, then installs the vtable 0x00644C00 and initialises its fields.
//
//   ZPICOBJ* __thiscall ZPICOBJ_ctor(ZPICOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x00455100, this, a1, a2, a3)      (base ctor, __thiscall, 3 stack args, RET 12; its result is ignored)
// 2. stores, ALL after the base call, in this order (the dwords at +0x2F and +0x33 are unaligned; none of the stores overlap):
//      dword +0x24 = 0;  dword +0x28 = 0;  dword +0 = 0x00644C00 (vtable);
//      dword +0x18 = +0x1C = +0x20 = 0x3F800000 (1.0f);
//      byte +0x2C = 0;  dword +0x33 = 0;  byte +0x2E = 0;  byte +0x2D = 1;  dword +0x2F = 0x00FFFFFF
// 3. EAX = this (ESI = ECX at entry; `mov eax, esi` is the last write to EAX; the earlier `xor eax,eax` is only the zero source for the stores)
// Verified in the function lab (tests/lab/ZPICOBJ_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPICOBJ_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x00455100, self, a1, a2, a3);
    wr<uint32_t>(self, 0x24, 0u);
    wr<uint32_t>(self, 0x28, 0u);
    wr<uint32_t>(self, 0x0, 0x00644C00u);
    wr<uint32_t>(self, 0x18, 0x3F800000u);
    wr<uint32_t>(self, 0x1C, 0x3F800000u);
    wr<uint32_t>(self, 0x20, 0x3F800000u);
    wr<uint8_t>(self, 0x2C, 0u);
    wr<uint32_t>(self, 0x33, 0u);
    wr<uint8_t>(self, 0x2E, 0u);
    wr<uint8_t>(self, 0x2D, 1u);
    wr<uint32_t>(self, 0x2F, 0x00FFFFFFu);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
