// FUN_005f1cd0 -- 0x005F1CD0 -- `mov al,1 ; ret 4`: a vtable method that ignores its argument and answers "true". Referenced from ten vtables (data refs 0x00661658, 0x006616D0, 0x006617A0,
// 0x00661BC8, 0x00661CA4, 0x00661D48, 0x00661E3C, 0x00661EC0, 0x006621C4, 0x00662248); no direct caller.
//
//   uint32_t __thiscall FUN_005f1cd0(void* this, uint32_t a1);      // RET 4; ECX is never read
//
//   return 1 ;                                                      // ONLY AL is written (`mov al,1`): EAX = (caller's EAX & 0xFFFFFF00) | 1
// EAX at the ret: `entryEax` (the hook stub copies the caller's EAX into EDX). The stack argument is popped and ignored.
// Verified in the function lab (tests/lab/FUN_005f1cd0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005f1cd0(void* /*self*/, uint32_t entryEax, uint32_t /*a1*/) {
    return (entryEax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
