// FUN_00527730 -- 0x00527730 -- constructor of the class with vtable 0x00659538 (dtor FUN_00527780): run the base/parent constructor 0x00527EC0 with the first argument, store the remaining
// arguments and set the vtable to 0x00659538. Returns this.
//
//   void* __thiscall FUN_00527730(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a1);                           // __thiscall, RET 0x4 (1 stack argument); its result is not used
//   this[+0x18] = a4;  this[+0x08] = a2;  byte this[+0x28] = 0;  this[+0x0C] = 0;  this[+0x24] = 0;  this[+0x14] = a3;  this[+0x1C] = a5;
//   this[+0x00] = 0x00659538;                       // vtable
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00527730.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00527730(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    h2::callThis<uint32_t>(0x00527EC0, self, a1);
    h2::wr<uint32_t>(self, 0x18, a4);
    h2::wr<uint32_t>(self, 0x08, a2);
    h2::wr<uint8_t>(self, 0x28, 0u);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    h2::wr<uint32_t>(self, 0x24, 0u);
    h2::wr<uint32_t>(self, 0x14, a3);
    h2::wr<uint32_t>(self, 0x1C, a5);
    h2::wr<uint32_t>(self, 0x00, 0x00659538u);
    return self;
}

} // namespace h2::impl
