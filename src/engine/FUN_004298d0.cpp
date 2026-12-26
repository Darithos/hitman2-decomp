// FUN_004298d0 -- 0x004298D0 -- geombuffer.cpp: try two removal helpers in turn and report whether either of them did NOT succeed in the first one / the second one.
//
//   uint32_t __thiscall FUN_004298d0(void* this, uint32_t a1, uint32_t a2);   // RET 8; EAX = (callee result & 0xFFFFFF00) | AL  (AL is the only byte written: `mov al,1` / `mov al,bl`)
//
//   r1 = 0x00429C90(this, a1, a2, 0);          // __thiscall, RET 12 (pushes: 0, a2, a1); writes EAX fully on every path (0 / 1 / loaded values)
//   if (!(r1 & 1)) return (r1 & 0xFFFFFF00) | 1;      // `not al ; test al,1 ; jz` -> `mov al,1`: the upper 24 bits of EAX are r1's
//   r2 = 0x00429DA0(this, a1, a2, 0);          // __thiscall, RET 12 (same pushes); writes EAX at its very first instruction (`mov eax,[esp+0xc]`), so never the entry EAX
//   return (r2 & 0xFFFFFF00) | ((r2 & 1) ? 0 : 1);    // `not al ; test al,1 ; mov al,1 ; jnz done ; mov al,bl(=0)`
//
// Callee EAX: both callees write all of EAX before any return path (read in decomp/lab/00429C90.asm and 00429DA0.asm), so plain calls and the partial-AL composition above reproduce the
// original; the bits 8..31 of the result are the second/first callee's. Verified in the function lab (tests/lab/FUN_004298d0.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_004298d0(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t r1 = h2::callThis<uint32_t>(0x00429C90, self, a1, a2, 0u);
    if (!(r1 & 1u)) return (r1 & 0xFFFFFF00u) | 1u;
    const uint32_t r2 = h2::callThis<uint32_t>(0x00429DA0, self, a1, a2, 0u);
    return (r2 & 0xFFFFFF00u) | ((r2 & 1u) ? 0u : 1u);
}

} // namespace h2::impl
