// ZBOUND_ctor -- 0x0042F490 -- constructor: run the ZSTDOBJ base constructor with the three arguments, then set the vtable pointer to 0x00640100.
//
//   ZBOUND* __thiscall ZBOUND_ctor(ZBOUND* this, uint32_t a, uint32_t b, uint32_t c);        // RET 0xC; EAX = this (ALWAYS)
//
// 0x00455100(this, a, b, c)     (ZSTDOBJ_ctor, __thiscall, RET 12; the original forwards its three stack arguments in the same order; result ignored)
// this->0x00 = 0x00640100       (vtable)
// return this;                  (mov eax, esi)
// The callee's result is overwritten by `mov eax, esi`, so no callee result reaches EAX.
// Verified in the function lab (tests/lab/ZBOUND_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZBOUND_ctor(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    h2::callThis<void>(0x00455100, self, a, b, c);
    wr<uint32_t>(self, 0, 0x00640100u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
