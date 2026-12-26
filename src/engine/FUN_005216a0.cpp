// FUN_005216a0 -- 0x005216A0 -- constructor of a small 0x14-byte helper object (called from the ZHITMAN2 constructor): store three arguments, clear two fields, then call 0x005216D0 to pick the
// current value. Returns this.
//
//   void* __thiscall FUN_005216a0(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; EAX = this (`mov eax,esi`, all of EAX)
//
//   [this+0x00] = a2;  [this+0x04] = a1;  [this+0x08] = a3;       // note the swap of a1 / a2
//   [this+0x0C] = 0;   byte [this+0x10] = 0;
//   0x005216D0(this);                                             // __thiscall, plain RET (reads ECX first); its result is dead (EAX is reloaded with this)
//   return this;
//
// Convention from the asm (`ret 0xc`, `mov esi,ecx`) and the only caller (inside ZHITMAN2's constructor 0x00511AE2).
// Verified in the function lab (tests/lab/FUN_005216a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005216a0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::wr<uint32_t>(self, 0x00, a2);
    h2::wr<uint32_t>(self, 0x04, a1);
    h2::wr<uint32_t>(self, 0x08, a3);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint8_t>(self, 0x10, 0u);
    h2::callThis<uint32_t>(0x005216D0, self);
    return self;
}

} // namespace h2::impl
