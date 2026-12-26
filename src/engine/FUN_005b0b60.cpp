// FUN_005b0b60 -- 0x005B0B60 -- thin wrapper: forward (a1, 8, a2, 0) to the 4-argument method 0x005B10B0 (SetVal family) on the same object. A slot of the CCom family
// (vtables 0x0063B2C0 / 0x0063B380 / 0x0065F270, only data references).
//
//   uint32_t __thiscall FUN_005b0b60(void* this, uint32_t a1, uint32_t a2);     // RET 8
//
// The original never touches ECX: the caller's ECX (this) goes straight through to the callee. Pushes: 0, a2, 8, a1 -> callee(this, a1, 8, a2, 0) with callee RET 0x10.
// EAX AT THE RET: the callee's result, untouched (the callee ends in a virtual call whose EAX at the call is its own value, so the entry EAX never matters).
// Verified in the function lab (tests/lab/FUN_005b0b60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b0b60(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    return h2::callThis<uint32_t>(0x005B10B0, self, a1, 8u, a2, 0u);
}

} // namespace h2::impl
