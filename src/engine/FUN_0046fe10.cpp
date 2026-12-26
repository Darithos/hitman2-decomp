// FUN_0046fe10 -- 0x0046FE10 -- getter: return the byte at this+0 in AL.
//
//   uint32_t __thiscall FUN_0046fe10(void* this);     // plain RET, no stack argument; EAX = (caller's EAX & 0xFFFFFF00) | [this+0]
//
//   return [this] ;                                    // `mov al,[ecx] ; ret`: only AL is written
//
// EAX AT THE RET: only AL is written (`mov al,[ecx]`), so EAX = (caller's EAX & 0xFFFFFF00) | al: `entryEax` (the hook stub passes the caller's EAX in EDX). About twenty direct callers
// (FreezeAimTarget, IsAiming, SetAimTarget, ClassFrameUpdate, ...): `mov ecx,...; call 0x0046FE10`, nothing pushed, the result is used as a byte there.
// Verified in the function lab (tests/lab/FUN_0046fe10.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0046fe10(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 0);
}

} // namespace h2::impl
