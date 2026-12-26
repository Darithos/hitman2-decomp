// FUN_0042aaa0 -- 0x0042AAA0 -- constructor: zero three dwords and store the argument in the fourth (caller ForceBufferNr 0x0042AE2F: `mov ecx,eax ; push esi ; call`).
//
//   void* __thiscall FUN_0042aaa0(void* this, uint32_t a);        // RET 4; EAX = this (`mov eax,ecx`), all of EAX
//
//   [this+0] = [this+4] = [this+8] = 0;  [this+0xC] = a;  return this;
//
// Verified in the function lab (tests/lab/FUN_0042aaa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_0042aaa0(void* self, void* /*edx*/, uint32_t a) {
    h2::wr<uint32_t>(self, 0, 0u);
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 8, 0u);
    h2::wr<uint32_t>(self, 0xc, a);
    return self;
}

} // namespace h2::impl
