// SpecialConstraint_Init -- 0x004DF160 -- SpecialConstraint::Init(int a, int b, int c) (particle3.cpp): store three dwords.
//
//   uint32_t __thiscall SpecialConstraint_Init(void* this, uint32_t a, uint32_t b, uint32_t c);   // RET 0xC; EAX = c (the last `mov eax,[esp+0xC]` stays in EAX, all of EAX)
//
//   [this+0] = a;  [this+4] = b;  [this+8] = c;  return c;
//
// PS2 twin: SpecialConstraint::Init. Verified in the function lab (tests/lab/SpecialConstraint_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall SpecialConstraint_Init(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    wr<uint32_t>(self, 0x0, a);
    wr<uint32_t>(self, 0x4, b);
    wr<uint32_t>(self, 0x8, c);
    return c;
}

} // namespace h2::impl
