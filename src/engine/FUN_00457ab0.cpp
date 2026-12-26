// FUN_00457ab0 -- 0x00457AB0 -- zmovement.cpp (module guess): raise the count [this+0x74] to index+1 when it is smaller (unsigned), then tail-jump
// into 0x00457900 with the same three arguments. A virtual method (tables 0x00646600 / 0x00646610 hold it; no direct caller), census r1225
// (no Ghidra function).
//
//   uint32_t __thiscall FUN_00457ab0(void* this, uint32_t a, uint32_t index, uint32_t f);   // RET (the target's) 12; reads ECX first (this)
//
//   if ([this+0x74] < index + 1) [this+0x74] = index + 1 ;     // unsigned (JAE skips); index + 1 wraps to 0 for 0xFFFFFFFF
//   jmp 0x00457900 ;                                            // __thiscall, RET 12, reads ECX first: stores a / f at this+0x18+index*8, adds f to +8
// The original rewrites its own argument slots 2 and 3 with the values they already hold (`mov [esp+0xc],eax` from [esp+0xc], `mov [esp+8],edx`
// from [esp+8]) before the jump: writes own arg slot, same value, a no-op for the caller (callee-pop) and for the target.
// tail jmp 0x00457900 as call: re-pushes 3 args (rule (k)): the target pops exactly the three dwords (RET 12) and sees the same values.
// EAX AT THE RET: the target's EAX: 0x00457900 writes all of EAX on its only path (`mov eax,[esp+8]` = index), so no preload is needed.
// Verified in the function lab (tests/lab/FUN_00457ab0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00457ab0(void* self, void* /*edx*/, uint32_t a, uint32_t index, uint32_t f) {
    const uint32_t n = index + 1u;
    if (h2::rd<uint32_t>(self, 0x74) < n) h2::wr<uint32_t>(self, 0x74, n);
    return h2::callThis<uint32_t>(0x00457900, self, a, index, f);
}

} // namespace h2::impl
