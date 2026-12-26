// FUN_00461ca0 -- 0x00461CA0 -- forward two arguments to two helpers, each with the two dwords at this+0x24 / this+0x28.
// Callers: AttackingTarget 0x00461C67 (`push ebp ; push ecx ; mov ecx,esi ; call`, result unused), FUN_00461990 0x004619BC (`push esi ; push esi ; mov ecx,edi ; call`, result unused).
//
//   uint32_t __thiscall FUN_00461ca0(void* this, uint32_t a1, uint32_t a2);     // RET 8
//
//   0x00461CE0(this, a2, [this+0x24], a1, [this+0x28]);        // __thiscall, RET 0x10 (four stack arguments)
//   return 0x00461D60(this, a2, [this+0x24], [this+0x28]);      // __thiscall, RET 0x0C (three stack arguments); [this+0x24]/[this+0x28] are RE-READ after the first call
//
// EAX = the result of 0x00461D60 (its first instruction is `mov eax,[ecx+0x6B3]` and every path ends with EAX written: no entry-EAX leak).
// Verified in the function lab (tests/lab/FUN_00461ca0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00461ca0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t f28 = h2::rd<uint32_t>(self, 0x28);
    const uint32_t f24 = h2::rd<uint32_t>(self, 0x24);
    h2::callThis<uint32_t>(0x00461CE0, self, a2, f24, a1, f28);
    const uint32_t g28 = h2::rd<uint32_t>(self, 0x28);
    const uint32_t g24 = h2::rd<uint32_t>(self, 0x24);
    return h2::callThis<uint32_t>(0x00461D60, self, a2, g24, g28);
}

} // namespace h2::impl
