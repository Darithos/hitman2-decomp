// FUN_005f4600 -- 0x005F4600 -- constructor: run the base constructor 0x005EC5A0(a1), clear four fields and install the vtable 0x00661F58. Returns this.
//
//   void* __thiscall FUN_005f4600(void* this, uint32_t a1);         // RET 4; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x005EC5A0(this, a1);                              // __thiscall, one stack argument (RET 4); its result is dead here
//   [this+0x63CA] = [this+0x63CE] = [this+0x63D2] = [this+0x63C6] = 0 ;     // in this order, after the call (the base constructor may write them)
//   [this] = 0x00661F58 ;                              // vtable pointer
//   return this;
//
// Direct callers (`push a1 ; mov ecx,eax ; call 0x005f4600`, EAX = the result read afterwards): FUN_005f34c0 at 0x005F34F9, FUN_005f3cb0 at 0x005F3CEA, FUN_005f4da0 at 0x005F4DDC.
// Verified in the function lab (tests/lab/FUN_005f4600.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_005f4600(void* self, void* /*edx*/, uint32_t a1) {
    h2::callThis<uint32_t>(0x005EC5A0, self, a1);
    h2::wr<uint32_t>(self, 0x63CA, 0u);
    h2::wr<uint32_t>(self, 0x63CE, 0u);
    h2::wr<uint32_t>(self, 0x63D2, 0u);
    h2::wr<uint32_t>(self, 0x63C6, 0u);
    h2::wr<uint32_t>(self, 0, 0x00661F58u);
    return self;
}

} // namespace h2::impl
