// FUN_004282d0 -- 0x004282D0 -- store through 0x00428260: *0x00428260(this, a1) = a2 (callers: GeomPtrToRef 0x004283B6, FUN_00427410 0x00427499).
//
//   void* __thiscall FUN_004282d0(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = p, the pointer returned by 0x00428260 (nothing overwrites it)
//
//   p = 0x00428260(this /*ECX passed straight through*/, a1);     // __thiscall, RET 4, returns a pointer (dereferenced right away)
//   *p = a2;  return p;
//
// Verified in the function lab (tests/lab/FUN_004282d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_004282d0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    void* const p = h2::callThis<void*>(0x00428260, self, a1);
    h2::wr<uint32_t>(p, 0, a2);
    return p;
}

} // namespace h2::impl
