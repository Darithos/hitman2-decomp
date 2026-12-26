// FUN_005b11c0 -- 0x005B11C0 -- CCom family slot 42 (+0xA8): look up a record through vtable slot 44 (+0xB0) and return its size field. Vtables 0x0063B2C0 / 0x0063B380 / 0x0065F270
// (data references only).
//
//   uint32_t __thiscall FUN_005b11c0(void* this, uint32_t a1);     // RET 4
//
//   p = this->vf44(a1, 0);                          // call [vt+0xB0], two stack arguments (targets 0x005B1790 / 0x005B1EC0: RET 8)
//   if (p == 0) return 0;                           // EAX is exactly 0 here (the test is on all of EAX)
//   return p->[8];
//
// Verified in the function lab (tests/lab/FUN_005b11c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b11c0(void* self, void* /*edx*/, uint32_t a1) {
    const uint32_t p = h2::vcall<uint32_t>(self, 44, a1, 0u);
    if (p == 0u) return 0u;
    return h2::rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 8);
}

} // namespace h2::impl
