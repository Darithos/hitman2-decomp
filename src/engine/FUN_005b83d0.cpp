// FUN_005b83d0 -- 0x005B83D0 -- iozip.cpp: constructor: clear ten fields, store a1 at +0x20 and the vtable 0x0065F570, then initialise through 0x005B8E40(a2, a3). Returns this.
//
//   void* __thiscall FUN_005b83d0(void* this, uint32_t a1, uint32_t a2, uint32_t a3);   // RET 0xC; EAX = this (`mov eax,esi` after the call, all of EAX)
//
//   [+0xC] [+0x24] [+0x28] [+0x14] [+0x10] [+0x18] [+0x1C] [+0x2C] [+0x34] [+0x30] = 0 ;  [+0x20] = a1 ;  [+0] = 0x0065F570 ;
//   this.0x005B8E40(a2, a3) ;                       // __thiscall, RET 8 (read from its asm), result ignored
//   return this ;
//
// Verified in the function lab (tests/lab/FUN_005b83d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005b83d0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    h2::wr<uint32_t>(self, 0xC, 0u);
    h2::wr<uint32_t>(self, 0x24, 0u);
    h2::wr<uint32_t>(self, 0x28, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint32_t>(self, 0x2C, 0u);
    h2::wr<uint32_t>(self, 0x34, 0u);
    h2::wr<uint32_t>(self, 0x30, 0u);
    h2::wr<uint32_t>(self, 0x20, a1);
    h2::wr<uint32_t>(self, 0x0, 0x0065F570u);
    h2::callThis<uint32_t>(0x005B8E40, self, a2, a3);
    return self;
}

} // namespace h2::impl
