// FUN_00526db0 -- 0x00526DB0 -- constructor of a ZHitmanAction subclass (vtable 0x0065945C, zhitman2actions.cpp): run the base constructor 0x00527EC0 with the first argument, then store the
// other constructor arguments, a zero dword at +0x1C and the class vtable 0x0065945C into this[0].
//
//   void* __thiscall FUN_00526db0(void* this, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x18; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a0);                       // __thiscall, one stack argument (RET 4); its result is dead (EAX is reloaded from ESI); the mock does not touch memory
//   this[+8] = a3;  this[+0xC] = a4;  this[+0x10] = a1;  this[+0x14] = a2;  this[+0x18] = a5;  this[0] = 0x0065945C;  this[+0x1C] = 0;   return this;
//
// Verified in the function lab (tests/lab/FUN_00526db0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00526db0(void* self, void* /*edx*/, uint32_t a0, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    h2::callThis<uint32_t>(0x00527EC0, self, a0);
    h2::wr<uint32_t>(self, 0x08, a3);
    h2::wr<uint32_t>(self, 0x0C, a4);
    h2::wr<uint32_t>(self, 0x10, a1);
    h2::wr<uint32_t>(self, 0x14, a2);
    h2::wr<uint32_t>(self, 0x18, a5);
    h2::wr<uint32_t>(self, 0x00, 0x0065945Cu);
    h2::wr<uint32_t>(self, 0x1C, 0u);
    return self;
}

} // namespace h2::impl
