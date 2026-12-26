// FUN_005b1aa0 -- 0x005B1AA0 -- constructor of the small view class with vtable 0x0065F270: store the vtable, a buffer pointer and a size. One caller (FUN_00415b60: `push 0x2000 ;
// push 0x006A6108 ; mov ecx,0x006A60F4 ; call`).
//
//   void* __thiscall FUN_005b1aa0(void* this, uint32_t a1, uint32_t a2);     // RET 8; EAX = this (`mov eax,ecx` first, never changed: all of EAX)
//
//   this->[0x00] = 0x0065F270 ;  this->[0x04] = a2 ;  this->[0x08] = a1 ;  this->[0x0C] = 0 ;      // in this order
//   return this;
//
// Verified in the function lab (tests/lab/FUN_005b1aa0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005b1aa0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::wr<uint32_t>(self, 0x00, 0x0065F270u);
    h2::wr<uint32_t>(self, 0x04, a2);
    h2::wr<uint32_t>(self, 0x08, a1);
    h2::wr<uint32_t>(self, 0x0C, 0u);
    return self;
}

} // namespace h2::impl
