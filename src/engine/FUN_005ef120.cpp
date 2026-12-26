// FUN_005ef120 -- 0x005EF120 -- vtable method (slot 113 of the class with vtable 0x00661810; data refs 0x006615E4, 0x006619D4): translate the offset stored at (a+4) into a pointer inside
// the record block at this->[0x4A04].
//
//   uint32_t __thiscall FUN_005ef120(void* this, void* a);   // RET 4; EAX = 0, or [a+4] + p: all of EAX on every path (xor eax,eax / EAX = a = 0 / EAX = [a+4] = 0 / the add)
//
//   p = [this+0x4A04] ; if (p == 0) return 0 ;
//   if (a == 0) return 0 ;                              // EAX = a = 0
//   t = [a+4] ; if (t == 0) return 0 ;                  // EAX = t = 0
//   return t + p ;
//
// Verified in the function lab (tests/lab/FUN_005ef120.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ef120(void* self, void* /*edx*/, void* a) {
    const uint32_t p = h2::rd<uint32_t>(self, 0x4A04);
    if (p == 0u) return 0u;
    if (a == nullptr) return 0u;
    const uint32_t t = h2::rd<uint32_t>(a, 4);
    if (t == 0u) return 0u;
    return t + p;
}

} // namespace h2::impl
