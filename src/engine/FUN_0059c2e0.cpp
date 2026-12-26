// FUN_0059c2e0 -- 0x0059C2E0 -- constructor of a small two-field object with vtable 0x0065E8C8 (timeslicing.h).
//
//   void* __thiscall FUN_0059c2e0(void* this, uint32_t a, uint32_t b);      // RET 8
//
//   this[0] = 0x0065E8C8 (vtable) ; this[4] = a ; this[8] = b ; return this ;     // EAX = ECX = this
// Verified in the function lab (tests/lab/FUN_0059c2e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059c2e0(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::wr<uint32_t>(self, 0, 0x0065E8C8u);
    h2::wr<uint32_t>(self, 4, a);
    h2::wr<uint32_t>(self, 8, b);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
