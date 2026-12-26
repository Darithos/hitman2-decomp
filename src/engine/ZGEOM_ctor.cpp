// ZGEOM constructor -- 0x0043BAF0 -- set the vtable, link the object with its owner, run 0x0043BC90 on the second argument, store the first argument.
//
//   ZGEOM* __thiscall ZGEOM_ctor(ZGEOM* this, uint32_t a1, uint32_t a2, void* owner);   // RET 12; EAX = this (ALWAYS)
//
// this->0x00 = 0x006412F8                (vtable)
// owner->0x54 = this
// this->0x08 = owner
// this->0x04 = 0
// 0x0043BC90(this, a2)                   (__thiscall, RET 4 -- ZGEOM_vf027, takes the name string; its result is ignored; the original's ECX still holds `this`)
// this->0x0C = a1
// this->0x10 = 0
// this->0x14 = 0
// The stores keep exactly this order (they may overlap when owner is near this, and the 0x0043BC90 call sits between the two groups).
// Verified in the function lab (tests/lab/ZGEOM_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZGEOM_ctor(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, void* owner) {
    const uint32_t me = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    wr<uint32_t>(self, 0x00, 0x006412F8u);
    wr<uint32_t>(owner, 0x54, me);
    wr<uint32_t>(self, 0x08, static_cast<uint32_t>(reinterpret_cast<uintptr_t>(owner)));
    wr<uint32_t>(self, 0x04, 0u);
    h2::callThis<uint32_t>(0x0043BC90, self, a2);
    wr<uint32_t>(self, 0x0C, a1);
    wr<uint32_t>(self, 0x10, 0u);
    wr<uint32_t>(self, 0x14, 0u);
    return self;
}

} // namespace h2::impl
