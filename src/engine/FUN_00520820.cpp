// FUN_00520820 -- 0x00520820 -- ZHITMAN2 (callers: FUN_00520760 at 0x00520766, FUN_005207E0 by a tail jump): consume a pending-flag byte: if the byte at +0x11EF is set, clear it and tail-call 0x00520870.
//
//   uint32_t __thiscall FUN_00520820(void* this);        // plain RET, no stack argument
//
//   if ([this+0x11EF] == 0) return ;                      // `mov al,[ecx+0x11EF] ; test al,al ; jz ret`: EAX = (caller's EAX & 0xFFFFFF00) | 0
//   [this+0x11EF] = 0 ;
//   jmp 0x00520870                                        // tail call: ECX = this, no stack argument (`mov eax,[ecx+0x11F0] ... ret`: writes ALL of EAX first thing, then returns it)
//
// EAX AT THE RET: early path = the caller's EAX with AL cleared: `uint32_t entryEax` (the hook stub copies the caller's EAX into EDX). Tail path = the result of 0x00520870, whose first
// instruction `mov eax,[ecx+0x11F0]` writes all of EAX and whose only `ret` returns it (callee-EAX rule: written on every path, so a plain call returns the right value; the original's `jmp` and
// a call + ret are indistinguishable for it).
// Verified in the function lab (tests/lab/FUN_00520820.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00520820(void* self, uint32_t entryEax) {
    if (h2::rd<uint8_t>(self, 0x11EF) == 0u) return entryEax & 0xFFFFFF00u;
    h2::wr<uint8_t>(self, 0x11EF, 0u);
    return h2::callThis<uint32_t>(0x00520870, self);
}

} // namespace h2::impl
