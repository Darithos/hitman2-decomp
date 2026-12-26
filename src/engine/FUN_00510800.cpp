// FUN_00510800 -- 0x00510800 -- (waypointrouts.cpp, a guess from the tracked row before it) compiler-generated dynamic initialiser of a file-scope object whose inline
// constructor only stores its vtable: [0x006AFD34] = 0x00658B54 (vtable: 0x00510810, 0x004070F0). Reached only by `jmp 0x00510800` at 0x005107F0, whose
// address is the CRT initializer-table entry 0x006804DC (_initterm calls it with no argument and ignores EAX). No other call / jump / dword reference.
// One of five neighbouring initialisers (0x00510740 / 70 / A0 / D0 / 0x00510800) of the globals 0x006AFD44 .. 0x006AFD34.
//
//   void __cdecl FUN_00510800(void);           // plain RET, no stack argument, ECX / EDX never read
//
// EAX is never written: the caller's EAX comes back (`entryEax`; the hook stub copies the caller's EAX into EDX).
// Size 11 = `mov dword ptr [imm32],imm32` (10) + `ret` (1), checked with capstone over the exe bytes; 0x90 padding follows.
// Verified in the function lab (tests/lab/FUN_00510800.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall FUN_00510800(void* /*ecx*/, uint32_t entryEax) {
    h2::gset<uint32_t>(0x006AFD34, 0x00658B54u);
    return entryEax;
}

} // namespace h2::impl
