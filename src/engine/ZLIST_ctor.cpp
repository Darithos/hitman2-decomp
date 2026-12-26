// ZLIST::ZLIST -- 0x00444DA0 -- constructor: ZGEOM base constructor (0x0043BAF0), clear the two child pointers, store the ZLIST vtable. Returns this.
//
//   ZLIST* __thiscall ZLIST_ctor(ZLIST* this, uint32_t a1, uint32_t a2, uint32_t a3);       // RET 12; EAX = this
//
// 1. 0x0043BAF0 (thiscall, ECX = this, 3 stack args a1, a2, a3 passed through in the same order; callee pops 12)
// 2. this->0x18 = 0;  this->0x1C = 0;  this->0x00 = 0x00643A50 (ZLIST vftable)      -- in this order, AFTER the base call (the base call stores its own vtable at +0)
// Returns EAX = this (the original is not void: the callers use the new object).
// Verified in the function lab (tests/lab/ZLIST_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLIST_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x0043BAF0, self, a1, a2, a3);
    wr<uint32_t>(self, 0x18, 0u);
    wr<uint32_t>(self, 0x1C, 0u);
    wr<uint32_t>(self, 0x00, 0x00643A50u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
