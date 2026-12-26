// FUN_005b31a0 -- 0x005B31A0 -- destructor body: reset the vtable pointer to 0x0065F328, then run the sub-object destructor 0x005FCB30 on the pointer stored at this+4 (when it is non-null).
//
//   uint32_t __thiscall FUN_005b31a0(void* this);                    // plain RET, no stack argument (callers: 0x00403CD3, 0x00403D57, three SEH unwind handlers: `mov ecx,...; call`, nothing pushed)
//
//   [this] = 0x0065F328;
//   c = [this+4];
//   if (c == 0) return;                                 // EAX not written: the CALLER's EAX comes back unchanged
//   jmp 0x005FCB30 (ECX = c)                            // a direct TAIL jump: the target's `ret` returns to our caller; EAX = the target's EAX
//
// EAX AT THE RET: on the null path nothing writes EAX, so the caller's EAX returns unchanged: the second parameter is `entryEax` (the hook stub copies the caller's EAX into EDX). On the
// other path EAX is whatever 0x005FCB30 leaves (it ends with calls through [esi+0x14]; its first instructions write EAX, so the entry EAX never survives that path).
// 0x005FCB30: __thiscall, no stack argument, plain RET (read from its asm); its result is returned.
// Verified in the function lab (tests/lab/FUN_005b31a0.cpp; EaxThunk, the target is mocked at the jmp site). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005b31a0(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0, 0x0065F328u);
    const void* const sub = h2::rdp(self, 4);
    if (sub == nullptr) return entryEax;
    return h2::callThis<uint32_t>(0x005FCB30, sub);
}

} // namespace h2::impl
