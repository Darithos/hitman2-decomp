// FUN_004c4fd0 -- 0x004C4FD0 -- (basecamera.cpp, a guess from the tracked row before it) compiler-generated dynamic initialiser of a file-scope object whose inline
// constructor only stores its vtable: [0x006AE18C] = 0x006526C4 (a 2-slot vtable: 0x004C4FE0, 0x004070F0). Reached only by `jmp 0x004C4FD0` at 0x004C4FC0, whose
// address is the CRT initializer-table entry 0x00680338 (_initterm calls it with no argument and ignores EAX). No other call / jump / dword reference.
//
//   void __cdecl FUN_004c4fd0(void);           // plain RET, no stack argument, ECX / EDX never read
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX).
// Size 11 = `mov dword ptr [imm32],imm32` (10) + `ret` (1), checked with capstone over the exe bytes; 0x90 padding follows.
// Verified in the function lab (tests/lab/FUN_004c4fd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004c4fd0(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006AE18C, 0x006526C4u);
    return entryEax;
}

} // namespace h2::impl
