// FUN_004e9ee0 -- 0x004E9EE0 -- (blankscreencamera.cpp, a guess from the tracked row before it) compiler-generated dynamic initialiser of a file-scope object whose
// inline constructor only stores its vtable: [0x006AEDBC] = 0x00653C34 (vtable: 0x004E9EF0, 0x004070F0). Reached only by `jmp 0x004E9EE0` at 0x004E9ED0, whose
// address is the CRT initializer-table entry 0x006803D0 (_initterm calls it with no argument and ignores EAX). No other call / jump / dword reference.
//
//   void __cdecl FUN_004e9ee0(void);           // plain RET, no stack argument, ECX / EDX never read
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX).
// Size 11 = `mov dword ptr [imm32],imm32` (10) + `ret` (1), checked with capstone over the exe bytes; 0x90 padding follows.
// Verified in the function lab (tests/lab/FUN_004e9ee0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004e9ee0(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006AEDBC, 0x00653C34u);
    return entryEax;
}

} // namespace h2::impl
