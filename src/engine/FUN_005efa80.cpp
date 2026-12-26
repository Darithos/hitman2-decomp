// FUN_005efa80 -- 0x005EFA80 -- sound-engine object getter: returns the unaligned dword at this+0x48A7.
//
//   uint32_t __thiscall FUN_005efa80(void* this);        // plain RET, no stack argument; EAX = [this+0x48A7] (all of EAX)
//
// Called directly from FUN_005ee4e0, FUN_005ee540 and FUN_005ee2b0 (`mov ecx,esi ; call 0x005EFA80`, nothing pushed: __thiscall). The field sits at an odd offset (packed struct): memcpy accessor.
// Verified in the function lab (tests/lab/FUN_005efa80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005efa80(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x48A7);
}

} // namespace h2::impl
