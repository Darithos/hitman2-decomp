// ZHitmanActionGeneric_ZHitmanActionGeneric -- 0x005269A0 -- constructor of ZHitmanActionGeneric (vtable 0x00659410, zhitman2actions.cpp): run the base constructor 0x00527EC0 with the first
// argument, then store the other constructor arguments (the last one as a byte at +0x1C) and the class vtable 0x00659410 into this[0].
//
//   void* __thiscall ZHitmanActionGeneric_ZHitmanActionGeneric(void* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6);   // RET 0x1C; EAX = this
//
//   0x00527EC0(this, a0);                       // __thiscall, one stack argument (RET 4); its result is dead (EAX is reloaded from ESI); the mock does not touch memory
//   this[+0x10] = a3;  this[+8] = a2;  this[+0xC] = a1;  this[+0x14] = a4;  this[+0x18] = a5;  this[+0x1C] (byte) = (uint8_t)a6;  this[0] = 0x00659410;   return this;
//
// The PS2 twin signature (unsigned, ZLNKWHANDS*, AnimHeader*, float, char const*, ZGEOM*, bool) agrees: the last argument is a bool stored as a byte.
// Verified in the function lab (tests/lab/ZHitmanActionGeneric_ZHitmanActionGeneric.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall ZHitmanActionGeneric_ZHitmanActionGeneric(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5, uint32_t a6) {
    h2::callThis<uint32_t>(0x00527EC0, self, a0);
    h2::wr<uint32_t>(self, 0x10, a3);
    h2::wr<uint32_t>(self, 0x08, a2);
    h2::wr<uint32_t>(self, 0x0C, a1);
    h2::wr<uint8_t>(self, 0x1C, static_cast<uint8_t>(a6));
    h2::wr<uint32_t>(self, 0x14, a4);
    h2::wr<uint32_t>(self, 0x18, a5);
    h2::wr<uint32_t>(self, 0x00, 0x00659410u);
    return self;
}

} // namespace h2::impl
