// FUN_00567410 -- 0x00567410 -- (guardarbiter_if.cpp) store the class vtable 0x0065D648 into [this] and return: `mov dword ptr [ecx],0x0065D648 ; ret`.
//
//   uint32_t __thiscall FUN_00567410(void* this);        // plain RET, no stack argument; EAX is NEVER written: the caller's EAX comes back (entryEax)
//
//   [this] = 0x0065D648;  return entryEax;
//
// Verified in the function lab (tests/lab/FUN_00567410.cpp), the original called through lab::EaxThunk with a random entry EAX. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00567410(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0065D648u);
    return entryEax;
}

} // namespace h2::impl
