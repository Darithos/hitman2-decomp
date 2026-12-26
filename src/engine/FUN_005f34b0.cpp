// FUN_005f34b0 -- 0x005F34B0 -- a callback that returns 1, popping four stack arguments it never reads (census r1225 row; its only reference is the
// immediate `push 0x5f34b0` at 0x005F3BF7 in FUN_005f3bf0, which hands it (with a 0) to 0x006194D0: a function pointer, no direct caller).
//
//   uint32_t __stdcall FUN_005f34b0(uint32_t, uint32_t, uint32_t, uint32_t);   // RET 0x10; ECX / EDX NOT read; EAX = 1 (`mov eax,1`)
//
// Convention from the bytes: `mov eax,1 ; ret 0x10`; written in the __fastcall form with unread ECX / EDX placeholders (rule (n)).
// Verified in the function lab (tests/lab/FUN_005f34b0.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005f34b0(void* /*ecx*/, void* /*edx*/, uint32_t /*a*/, uint32_t /*b*/, uint32_t /*c*/, uint32_t /*d*/) {
    return 1u;
}

} // namespace h2::impl
