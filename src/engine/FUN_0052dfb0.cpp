// FUN_0052dfb0 -- 0x0052DFB0 -- (module unknown; the tracked row before it is attributed to winevents.h) compiler-generated dynamic initialiser of a file-scope object
// whose inline constructor only stores its vtable: [0x006AFE60] = 0x00659A1C (vtable: 0x0052DFC0, 0x004070F0). Reached only by `jmp 0x0052DFB0` at 0x0052DFA0, whose
// address is the CRT initializer-table entry 0x006804E8 (_initterm calls it with no argument and ignores EAX). No other call / jump / dword reference.
//
//   void __cdecl FUN_0052dfb0(void);           // plain RET, no stack argument, ECX / EDX never read
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX).
// Size 11 = `mov dword ptr [imm32],imm32` (10) + `ret` (1), checked with capstone over the exe bytes; 0x90 padding follows.
// Verified in the function lab (tests/lab/FUN_0052dfb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_0052dfb0(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006AFE60, 0x00659A1Cu);
    return entryEax;
}

} // namespace h2::impl
