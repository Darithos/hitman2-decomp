// ZSHAPE constructor -- 0x0044F5B0 -- runs the ZGEOM base constructor 0x0043BAF0 with the same three arguments, then installs the ZSHAPE vtable and two fields.
//
//   ZSHAPE* __thiscall ZSHAPE_ctor(ZSHAPE* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this
//
// 1. callThis(0x0043BAF0, this, a1, a2, a3)      (ZGEOM base constructor, __thiscall, RET 12; its result is ignored)
// 2. *(uint32_t*)(this + 0x00) = 0x00645BF8      (ZSHAPE vtable, written AFTER the base call so it overwrites whatever the base stored at +0)
//    *(float*)   (this + 0x18) = -1.0f           (raw bits 0xBF800000)
//    *(uint32_t*)(this + 0x1C) = 0
// 3. EAX = this (ESI = ECX at entry); the base constructor's result does not reach EAX
// Verified in the function lab (tests/lab/ZSHAPE_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSHAPE_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043BAF0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x0, 0x00645BF8u);
    wr<uint32_t>(self, 0x18, 0xBF800000u);
    wr<uint32_t>(self, 0x1C, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
