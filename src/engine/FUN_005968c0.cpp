// FUN_005968c0 -- 0x005968C0 -- (vehicle.cpp) constructor body: store the vtable 0x0065E66C, clear this+0x10, run 0x00596A20 on this. Returns this.
//
//   void* __thiscall FUN_005968c0(void* this);        // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   [this] = 0x0065E66C;  [this+0x10] = 0;
//   0x00596A20(this);                  // __thiscall, no stack argument, plain RET (stores three float constants at +0x29, +0x2D, +0x31); result unused
//   return this;
//
// Verified in the function lab (tests/lab/FUN_005968c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005968c0(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0x0065E66Cu);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::callThis<uint32_t>(0x00596A20, self);
    return self;
}

} // namespace h2::impl
