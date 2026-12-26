// FUN_00551d90 -- 0x00551D90 -- register the exit handler 0x00551DA0 with the CRT (`atexit(0x551DA0)`): `push 0x551da0 ; call 0x005A1CFE ; pop ecx ; ret`. A static-initialiser stub of
// optionsmenu.cpp, reached by the unconditional call at 0x00551D35.
//
//   uint32_t __cdecl FUN_00551d90(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x00551DA0);           // __cdecl (plain RET; the caller's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_00551d90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00551d90() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00551DA0u);
}

} // namespace h2::impl
