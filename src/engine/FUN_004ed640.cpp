// FUN_004ed640 -- 0x004ED640 -- (module unknown; the tracked row before it is attributed to sysmemnew.h) compiler-generated dynamic initialiser of a file-scope object
// whose inline constructor only stores its vtable: [0x006AEE70] = 0x00654228 (vtable: 0x004ED650, 0x004070F0). Reached only by `jmp 0x004ED640` at 0x004ED630, whose
// address is the CRT initializer-table entry 0x006803E4 (_initterm calls it with no argument and ignores EAX). No other call / jump / dword reference.
//
//   void __cdecl FUN_004ed640(void);           // plain RET, no stack argument, ECX / EDX never read
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX).
// Size 11 = `mov dword ptr [imm32],imm32` (10) + `ret` (1), checked with capstone over the exe bytes; 0x90 padding follows.
// Verified in the function lab (tests/lab/FUN_004ed640.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_004ed640(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006AEE70, 0x00654228u);
    return entryEax;
}

} // namespace h2::impl
