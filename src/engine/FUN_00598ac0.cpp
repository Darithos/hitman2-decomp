// FUN_00598ac0 -- 0x00598AC0 -- (movealongpath.cpp, CMoveAlongPath) run the base constructor 0x005C5CC0 on this, then clear the byte at this+0x6D. Returns this.
//
//   void* __thiscall FUN_00598ac0(void* this);        // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005C5CC0(this);                  // __thiscall, no stack argument, plain RET (COLI constructor: sets [+0x34], [+0x44], [+0x6C]); its result is not used
//   byte [this + 0x6D] = 0;
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00598ac0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00598ac0(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x005C5CC0, self);
    h2::wr<uint8_t>(self, 0x6D, 0);
    return self;
}

} // namespace h2::impl
