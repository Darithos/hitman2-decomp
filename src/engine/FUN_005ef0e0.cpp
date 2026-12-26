// FUN_005ef0e0 -- 0x005EF0E0 -- vtable method (slot 21 of the classes with vtables 0x00661420 / 0x00661810; data refs 0x00661474, 0x00661864; the callee of FUN_005eeeb0's second
// virtual call): translate an offset `a` into a pointer inside the record block at this->[0x4A04].
//
//   uint32_t __thiscall FUN_005ef0e0(void* this, uint32_t a);   // RET 4; EAX = p + a, or 0 (all of EAX on every path: `xor eax,eax`, p = 0, or the add)
//
//   p = [this+0x4A04] ; if (p == 0) return 0 ;         // EAX = p = 0
//   if (a == 0) return 0 ;                             // `xor eax,eax`
//   return p + a ;
//
// Verified in the function lab (tests/lab/FUN_005ef0e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ef0e0(void* self, void* /*edx*/, uint32_t a) {
    const uint32_t p = h2::rd<uint32_t>(self, 0x4A04);
    if (p == 0u) return 0u;
    if (a == 0u) return 0u;
    return p + a;
}

} // namespace h2::impl
