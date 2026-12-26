// FUN_005f8d30 -- 0x005F8D30 -- constructor: clear five dwords, then run the initialiser 0x005F8DA0. Returns this.
//
//   void* __thiscall FUN_005f8d30(void* this);                      // plain RET, no stack argument; EAX = this (`mov eax,esi`, all of EAX)
//
//   [this] = [this+4] = [this+8] = [this+0x810] = [this+0x80C] = 0 ;     // in this order, before the call
//   0x005F8DA0(this);                                  // __thiscall, no stack argument (its body ends in a tail jump to 0x005F94B0, plain RET); result dead
//   return this;
//
// Direct caller: FUN_005ed720 at 0x005ED755 (`lea ecx,[esi+0x3e] ; call 0x005f8d30`).
// Verified in the function lab (tests/lab/FUN_005f8d30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f8d30(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0u);
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 8, 0u);
    h2::wr<uint32_t>(self, 0x810, 0u);
    h2::wr<uint32_t>(self, 0x80C, 0u);
    h2::callThis<uint32_t>(0x005F8DA0, self);
    return self;
}

} // namespace h2::impl
