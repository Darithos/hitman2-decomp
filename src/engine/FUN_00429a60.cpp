// FUN_00429a60 -- 0x00429A60 -- two-step check of a pair (a1, a2): true unless both helper calls report a hit (callers: six sites around 0x004296FE..0x004299A4, `mov ecx,esi ; push ... ; call`).
//
//   uint32_t __thiscall FUN_00429a60(void* this, uint32_t a1, uint32_t a2);       // RET 8; EAX = (callee result & 0xFFFFFF00) | AL, see below
//
//   r1 = 0x00429C90(this, a1, a2, 1);                          // __thiscall, RET 12 (3 stack arguments); the result is tested with `test al,1`
//   if (!(r1 & 1)) { AL = 1;  return }
//   r2 = 0x00429DA0(this, a1, a2, 1);                          // __thiscall, RET 12
//   AL = (r2 & 1) ? 0 : 1                                      // `test al,1 ; mov al,1 ; jz skip ; mov al,bl` with BL = 0
//
// EAX AT THE RET: only AL is written (`mov al,1` / `mov al,bl`); the upper 24 bits are those of the LAST callee's EAX (r1 on the first path, r2 on the second). Both callees write all of EAX
// on every ret (read in their asm: `xor eax,eax` / `mov eax,imm` / `mov eax,[esp+..]`), so the entry EAX is never visible: no entryEax. The caller tests only AL.
// Verified in the function lab (tests/lab/FUN_00429a60.cpp), both callees mocked with RET 12; the full EAX is compared. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429a60(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x00429C90, self, a1, a2, 1u);
    if ((r1 & 1u) == 0u) return (r1 & 0xFFFFFF00u) | 1u;
    const uint32_t r2 = h2::callThis<uint32_t>(0x00429DA0, self, a1, a2, 1u);
    return (r2 & 0xFFFFFF00u) | ((r2 & 1u) != 0u ? 0u : 1u);
}

} // namespace h2::impl
