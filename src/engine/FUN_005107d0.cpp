// FUN_005107d0 -- 0x005107D0 -- (waypointrouts.cpp, a guess from the tracked row before it) compiler-generated dynamic initialiser of a file-scope object whose inline
// constructor only stores its vtable: [0x006AFD38] = 0x00658B4C (vtable: 0x005107E0, 0x004070F0). Reached only by `jmp 0x005107D0` at 0x005107C0, whose
// address is the CRT initializer-table entry 0x006804D8 (_initterm calls it with no argument and ignores EAX). No other call / jump / dword reference.
// One of five neighbouring initialisers (0x00510740 / 70 / A0 / D0 / 0x00510800) of the globals 0x006AFD44 .. 0x006AFD34.
//
//   void __cdecl FUN_005107d0(void);           // plain RET, no stack argument, ECX / EDX never read
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX).
// Size 11 = `mov dword ptr [imm32],imm32` (10) + `ret` (1), checked with capstone over the exe bytes; 0x90 padding follows.
// Verified in the function lab (tests/lab/FUN_005107d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_005107d0(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006AFD38, 0x00658B4Cu);
    return entryEax;
}

} // namespace h2::impl
