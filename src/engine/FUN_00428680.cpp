// FUN_00428680 -- 0x00428680 -- constructor-style wrapper: run 0x004284F0 (a pool/allocator init on this: (a1, a2), sets this+0..0x10) and return this (callers FUN_004259C0 0x00425AE9/0x00425B53/0x00425B98:
// `mov ecx,eax ; push ebx ; push ebp ; call`).
//
//   void* __thiscall FUN_00428680(void* this, uint32_t a1, uint32_t a2);       // RET 8; EAX = this (`mov eax,esi`, all of EAX)
//
//   0x004284F0(this, a1, a2);                    // __thiscall, RET 8 (read in its asm); its result is not used
//   return this;
//
// Argument order: `push eax(a2) ; push ecx(a1) ; call` = the callee's (a1, a2). The callee installs an SEH frame of its own; irrelevant here (mocked in the lab).
// Verified in the function lab (tests/lab/FUN_00428680.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

void* __fastcall FUN_00428680(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    h2::callThis<uint32_t>(0x004284F0, self, a1, a2);
    return self;
}

} // namespace h2::impl
