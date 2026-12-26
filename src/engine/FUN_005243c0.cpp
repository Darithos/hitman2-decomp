// FUN_005243c0 -- 0x005243C0 -- constructor of a ZHitmanAction subclass (vtable 0x006592BC, zhitman2actions.cpp): run the base constructor 0x00527EC0 with the first argument, then store the
// other constructor arguments, a zero byte at +0x24 and the class vtable 0x006592BC into this[0].
//
//   void* __thiscall FUN_005243c0(void* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);   // RET 0x1C; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a0);                       // __thiscall, one stack argument (RET 4); its result is dead (EAX is reloaded from ESI); the mock does not touch memory
//   this[+0x10] = a5;  this[+8] = a2;  this[+0xC] = a3;  this[+0x1C] = a1;  this[+0x14] = a4;  this[+0x18] = a6;  this[0] = 0x006592BC;  this[+0x24] (byte) = 0;   return this;
//
// Verified in the function lab (tests/lab/FUN_005243c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005243c0(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    h2::callThis<uint32_t>(0x00527EC0, self, a0);
    h2::wr<uint32_t>(self, 0x10, a5);
    h2::wr<uint32_t>(self, 0x08, a2);
    h2::wr<uint32_t>(self, 0x0C, a3);
    h2::wr<uint32_t>(self, 0x1C, a1);
    h2::wr<uint32_t>(self, 0x14, a4);
    h2::wr<uint32_t>(self, 0x18, a6);
    h2::wr<uint32_t>(self, 0x00, 0x006592BCu);
    h2::wr<uint8_t>(self, 0x24, 0);
    return self;
}

} // namespace h2::impl
