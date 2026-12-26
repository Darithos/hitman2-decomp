// FUN_00527e00 -- 0x00527E00 -- constructor of the class with vtable 0x006595C0 (dtor FUN_00527e30): derived from FUN_00527730's class: run the base/parent constructor 0x00527730 with the first argument, store the remaining
// arguments and set the vtable to 0x006595C0. Returns this.
//
//   void* __thiscall FUN_00527e00(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527730(this, a1, a2, a3, a4, a5);                           // __thiscall, RET 0x14 (5 stack arguments); its result is not used
//   this[+0x00] = 0x006595C0;                       // vtable
//   return this;
//
// Verified in the function lab (tests/lab/FUN_00527e00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00527e00(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    h2::callThis<uint32_t>(0x00527730, self, a1, a2, a3, a4, a5);
    h2::wr<uint32_t>(self, 0x00, 0x006595C0u);
    return self;
}

} // namespace h2::impl
