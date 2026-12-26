// FUN_005e3210 -- 0x005E3210 -- copy a record from two pointers into this: a dword from the first, a byte from the second; returns this.
//
//   void* __thiscall FUN_005e3210(void* this, const uint32_t* pa, const uint8_t* pb);       // RET 8 (callers FUN_005E2BF0 at 0x005E2CFA/0x005E2D50/0x005E2D7C); EAX = this (`mov eax,ecx`)
//
//   *(uint32_t*)this = *pa;                  // dword first ...
//   *(uint8_t*)(this + 4) = *pb;             // ... then the byte is read: AFTER the dword store (pb may alias this: the load comes after the store in the original)
//   return this;
// Verified in the function lab (tests/lab/FUN_005e3210.cpp, with pb aliasing this+0..4). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

void* __fastcall FUN_005e3210(void* self, void* /*edx*/, const void* pa, const void* pb) {
    const uint32_t d = h2::rd<uint32_t>(pa, 0);
    h2::wr<uint32_t>(self, 0, d);
    const uint8_t b = h2::rd<uint8_t>(pb, 0);
    h2::wr<uint8_t>(self, 4, b);
    return self;
}

} // namespace h2::impl
