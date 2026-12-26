// FUN_00525c80 -- 0x00525C80 -- constructor of a ZHitmanAction subclass (vtable 0x00659380, zhitman2actions.cpp): run the base constructor 0x00527EC0 with the first argument, then store the
// other constructor arguments, three zeroed dwords at +0x18/+0x1C/+0x20, a zero byte at +0x2C and the class vtable 0x00659380 into this[0].
//
//   void* __thiscall FUN_00525c80(void* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x14; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a0);                       // __thiscall, one stack argument (RET 4); its result is dead (EAX is reloaded from ESI); the mock does not touch memory
//   this[+0x10] = a2;  this[+8] = a3;  this[+0x18] = this[+0x1C] = this[+0x20] = 0;  this[+0x2C] (byte) = 0;  this[+0xC] = a1;  this[+0x14] = a4;  this[0] = 0x00659380;   return this;
//
// Verified in the function lab (tests/lab/FUN_00525c80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00525c80(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    h2::callThis<uint32_t>(0x00527EC0, self, a0);
    h2::wr<uint32_t>(self, 0x10, a2);
    h2::wr<uint32_t>(self, 0x08, a3);
    h2::wr<uint32_t>(self, 0x18, 0u);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    h2::wr<uint32_t>(self, 0x20, 0u);
    h2::wr<uint8_t>(self, 0x2C, 0);
    h2::wr<uint32_t>(self, 0x0C, a1);
    h2::wr<uint32_t>(self, 0x14, a4);
    h2::wr<uint32_t>(self, 0x00, 0x00659380u);
    return self;
}

} // namespace h2::impl
