// FUN_004650e0 -- 0x004650E0 -- (zactor.cpp) an EMPTY `$E` atexit destructor wrapper: the whole function is a bare `RET` (0xC3, followed by 0x90 padding).
// Registered by `push 0x004650E0 ; call _atexit 0x005A1CFE ; add esp,4` at 0x00464C1F (a guarded static initializer, guard byte 0x006AB77C bit 2); the CRT's exit()
// calls it once at process end with no argument. No direct call / jump to it exists in .text (raw E8/E9 scan).
//
//   void __cdecl FUN_004650e0(void);                    // plain RET, no stack argument, ECX / EDX never read
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX). doexit ignores it.
// Verified in the function lab (tests/lab/FUN_004650e0.cpp), the full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_004650e0(void* /*ecx*/, uint32_t entryEax) {
    return entryEax;
}

} // namespace h2::impl
