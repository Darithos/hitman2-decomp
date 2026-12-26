// FUN_005add00 -- 0x005ADD00 -- constructor: vtable 0x0065EF70 and two zeroed fields (timeslicing.h; the vtable is the one FUN_005add80 resets).
//
//   void* __thiscall FUN_005add00(void* this);      // plain RET, no stack argument
//
//   this[0] = 0x0065EF70 ; this[4] = 0 ; this[8] = 0 ; return this ;       // EAX = ECX = this
// Verified in the function lab (tests/lab/FUN_005add00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005add00(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0, 0x0065EF70u);
    h2::wr<uint32_t>(self, 4, 0u);
    h2::wr<uint32_t>(self, 8, 0u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
