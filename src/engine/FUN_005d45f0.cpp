// FUN_005d45f0 -- 0x005D45F0 -- (inline:scriptdll.h) a factory entry of the function table at 0x00660F88 (its first function slot, dword 0x00660F88): hands its SECOND
// stack argument as `this` to 0x005D4600 and returns that call's result. ECX / EDX never read, `RET 8`, the first argument is never read:
//
//   uint32_t __stdcall FUN_005d45f0(uint32_t /*unused*/, void* p);   // (a thiscall caller through the table would pass an unread ECX: same bytes)
//
//   mov ecx,[esp+8] ; call 0x005D4600 ; ret 8                          EAX = the result of 0x005D4600
//
// 0x005D4600 (thiscall, plain RET, no stack argument; an SEH-framed allocation 0x005D4FD0(0x18) followed by a constructor call 0x005E1030 on the new block, ESI = p
// pushed before it) never hands its caller's EAX back: its allocator 0x005D4FD0 writes EAX in its first instruction (`mov eax,[0x006643CC]`), and the 0 path does
// `xor eax,eax`; it does not read EDX. So a plain call is enough (no preload thunk).
// Declared `__fastcall(ecx, edx, a1, p)` (rule (n)). Verified in tests/lab/FUN_005d45f0.cpp. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_005d45f0(void* /*ecx*/, void* /*edx*/, uint32_t /*a1*/, void* p) {
    return h2::callThis<uint32_t>(0x005D4600, p);
}

} // namespace h2::impl
