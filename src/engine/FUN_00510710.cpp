// FUN_00510710 -- 0x00510710 -- register the exit handler 0x00510720 with the CRT (`atexit(0x510720)`): `push 0x510720 ; call 0x005A1CFE ; pop ecx ; ret`. A static-initialiser stub
// (called once from 0x005106D5 at start-up).
//
//   uint32_t __cdecl FUN_00510710(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x00510720);           // __cdecl (plain RET; the caller's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_00510710.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00510710() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00510720u);
}

} // namespace h2::impl
