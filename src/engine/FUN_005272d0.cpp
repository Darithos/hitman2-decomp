// FUN_005272d0 -- 0x005272D0 -- constructor of the class with vtable 0x006594A4 (dtor FUN_005272f0): run the base/parent constructor 0x00527EC0 with the first argument, store the remaining
// arguments and set the vtable to 0x006594A4. Returns this.
//
//   void* __thiscall FUN_005272d0(void* this, uint32_t a1);   // RET 0x4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x00527EC0(this, a1);                           // __thiscall, RET 0x4 (1 stack argument); its result is not used
//   this[+0x00] = 0x006594A4;                       // vtable
//   return this;
//
// Verified in the function lab (tests/lab/FUN_005272d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005272d0(void* self, void* /*edx*/, uint32_t a1) {
    h2::callThis<uint32_t>(0x00527EC0, self, a1);
    h2::wr<uint32_t>(self, 0x00, 0x006594A4u);
    return self;
}

} // namespace h2::impl
