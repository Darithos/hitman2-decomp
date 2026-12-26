// FUN_005b0b00 -- 0x005B0B00 -- thin wrapper: forward (a1, 4, a3, a2, 0) to the 5-argument method 0x005B0F80 (AddValOfType) on the same object. A slot of the CCom family
// (vtables 0x0063B2C0 / 0x0063B380 / 0x0065F270, only data references).
//
//   uint32_t __thiscall FUN_005b0b00(void* this, uint32_t a1, uint32_t a2, uint32_t a3);     // RET 0xC
//
// The original never touches ECX: the caller's ECX (this) goes straight through to the callee, which reads it first (`mov [esp+0xc],ecx`) and uses it as the object whose
// vtable slot 43 (+0xAC) it calls. Pushes (last pushed = first C argument): 0, a2, a3, 4, a1 -> callee(this, a1, 4, a3, a2, 0), callee RET 0x14 (5 stack arguments).
// EAX AT THE RET: the callee's result, untouched. The callee writes EAX before its final virtual call on every path (its EAX at that call is its own table address / 0),
// so the entry EAX never reaches the return value and no preload is needed here.
// Verified in the function lab (tests/lab/FUN_005b0b00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b0b00(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    return h2::callThis<uint32_t>(0x005B0F80, self, a1, 4u, a3, a2, 0u);
}

} // namespace h2::impl
