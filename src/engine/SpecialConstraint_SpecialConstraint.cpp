// SpecialConstraint_SpecialConstraint -- 0x004DF140 -- SpecialConstraint::SpecialConstraint() (particle3.cpp): constructor, marks both indices unused.
//
//   void* __thiscall SpecialConstraint_SpecialConstraint(void* this);    // plain RET, no stack argument; EAX = this (`mov eax,ecx` first, all of EAX)
//
//   [this+4] = -1;  [this+0] = -1;  [this+8] = 0;  return this;
//
// PS2 twin: SpecialConstraint::SpecialConstraint. Verified in the function lab (tests/lab/SpecialConstraint_SpecialConstraint.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

void* __fastcall SpecialConstraint_SpecialConstraint(void* self, void* /*edx*/) {
    wr<uint32_t>(self, 0x4, 0xFFFFFFFFu);
    wr<uint32_t>(self, 0x0, 0xFFFFFFFFu);
    wr<uint32_t>(self, 0x8, 0u);
    return self;
}

} // namespace h2::impl
