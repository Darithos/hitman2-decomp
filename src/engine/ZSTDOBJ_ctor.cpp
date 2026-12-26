// ZSTDOBJ_ctor -- 0x00455100 -- constructor: run the ZGEOM base constructor with the three arguments, then set the vtable pointer to 0x00646078.
//
//   ZSTDOBJ* __thiscall ZSTDOBJ_ctor(ZSTDOBJ* this, uint32_t a, uint32_t b, ZObj* c);        // RET 0xC; EAX = this (ALWAYS)
//
// 0x0043BAF0(this, a, b, c)     (ZGEOM_ctor, __thiscall, RET 12; the original forwards its three stack arguments in the same order; result ignored)
// this->0x00 = 0x00646078       (vtable)
// return this;                  (mov eax, esi)
// Verified in the function lab (tests/lab/ZSTDOBJ_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSTDOBJ_ctor(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    h2::callThis<void>(0x0043BAF0, self, a, b, c);
    wr<uint32_t>(self, 0, 0x00646078u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
