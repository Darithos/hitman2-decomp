// FUN_005b0b80 -- 0x005B0B80 -- thin wrapper: forward (a1, 2, a4, a2, a3) to the 5-argument method 0x005B0F80 (AddValOfType) on the same object. A slot of the CCom family
// (vtables 0x0063B2C0 / 0x0063B380 / 0x0065F270, only data references).
//
//   uint32_t __thiscall FUN_005b0b80(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);     // RET 0x10
//
// The original never touches ECX: the caller's ECX (this) goes straight through to the callee. Pushes: a3, a2, a4, 2, a1 -> callee(this, a1, 2, a4, a2, a3), callee RET 0x14.
// EAX AT THE RET: the callee's result, untouched (the callee writes EAX before its final virtual call on every path, so the entry EAX never matters).
// Verified in the function lab (tests/lab/FUN_005b0b80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b0b80(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    return h2::callThis<uint32_t>(0x005B0F80, self, a1, 2u, a4, a2, a3);
}

} // namespace h2::impl
