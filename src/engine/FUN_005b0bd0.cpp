// FUN_005b0bd0 -- 0x005B0BD0 -- thin wrapper: forward (a1, 8, a4, a2, a3*4) to the 5-argument method 0x005B0F80 (AddValOfType) on the same object (an array of qword values: the
// count a3 becomes a byte size, here *4 as in the dword variant). A slot of the CCom family (vtables 0x0063B2C0 / 0x0063B380 / 0x0065F270, only data references).
//
//   uint32_t __thiscall FUN_005b0bd0(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);     // RET 0x10
//
// The original never touches ECX: the caller's ECX (this) goes straight through to the callee. `lea edx,[eax*4]` = a3*4 modulo 2^32. Pushes: a3*4, a2, a4, 8, a1 ->
// callee(this, a1, 8, a4, a2, a3*4), callee RET 0x14.
// EAX AT THE RET: the callee's result, untouched (the callee writes EAX before its final virtual call on every path, so the entry EAX never matters).
// Verified in the function lab (tests/lab/FUN_005b0bd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b0bd0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    return h2::callThis<uint32_t>(0x005B0F80, self, a1, 8u, a4, a2, a3 * 4u);
}

} // namespace h2::impl
