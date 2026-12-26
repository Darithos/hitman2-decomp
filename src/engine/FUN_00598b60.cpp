// FUN_00598b60 -- 0x00598B60 -- (movealongpath.cpp) store two arguments at this+4 / this+8, reset the start time through 0x00598B90, set the byte this+0x10 to 1. Returns this.
//
//   void* __thiscall FUN_00598b60(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = this (`mov eax,esi`, all of EAX)
//
//   [this+8] = a2;  [this+4] = a1;
//   0x00598B90(this);                  // __thiscall, no stack argument, plain RET (a tail jump chain to SetStartTime 0x00598BA0); result unused
//   byte [this+0x10] = 1;
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00598b60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00598b60(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::wr<uint32_t>(self, 8, a2);
    h2::wr<uint32_t>(self, 4, a1);
    h2::callThis<uint32_t>(0x00598B90, self);
    h2::wr<uint8_t>(self, 0x10, 1);
    return self;
}

} // namespace h2::impl
