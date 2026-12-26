// FUN_0045fd60 -- 0x0045FD60 -- constructor (ZPlayer, caller 0x0045B645): run the base-class constructor 0x005B33F0 with the first two arguments, store the third argument at
// this+0x104 and the vtable pointer 0x00646ED0 at this+0. Returns this.
//
//   void* __thiscall FUN_0045fd60(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005B33F0(this, a1, a2);        // __thiscall, two stack arguments (RET 8, reads ECX); its result is dead (it returns this, but the original does not use it)
//   [this+0x104] = a3;
//   [this]       = 0x00646ED0;       // vtable pointer (an immediate, not a global read)
//   return this;
//
// The original loads a2 = [esp+8] before it pushes ESI and a1 after: pushes a2 then a1 (a1 is the first C argument).
// Verified in the function lab (tests/lab/FUN_0045fd60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_0045fd60(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::callThis<uint32_t>(0x005B33F0, self, a1, a2);
    h2::wr<uint32_t>(self, 0x104, a3);
    h2::wr<uint32_t>(self, 0, 0x00646ED0u);
    return self;
}

} // namespace h2::impl
