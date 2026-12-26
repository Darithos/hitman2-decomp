// ZFONT constructor -- 0x004C05C0 -- runs the base-class constructor 0x004B9320 (ZWINOBJ_ctor) with the same three arguments, then installs the ZFONT vtable 0x00650C48.
//
//   ZFONT* __thiscall ZFONT_ctor(ZFONT* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 12; EAX = this (ALWAYS)
//
// 1. callThis(0x004B9320, this, a1, a2, a3)      (base ctor, __thiscall, RET 12; its result is ignored)
// 2. *(uint32_t*)this = 0x00650C48               (the only store; it comes AFTER the base call, so it overwrites the base ctor's own vtable at +0)
// 3. EAX = this (ESI = ECX at entry)
// Verified in the function lab (tests/lab/ZFONT_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZFONT_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x004B9320, self, a1, a2, a3);
    wr<uint32_t>(self, 0x0, 0x00650C48u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
