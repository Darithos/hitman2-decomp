// FUN_0050e770 -- 0x0050E770 -- register the exit handler 0x0050E780 with the CRT (`atexit(0x50E780)`): `push 0x50E780 ; call 0x005A1CFE ; pop ecx ; ret`. Reached from a static-initialiser thunk
// (call at 0x0050E735, inside code Ghidra has no function for).
//
//   uint32_t __cdecl FUN_0050e770(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x0050E780);           // __cdecl (plain RET; the `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_0050e770.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_0050e770() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x0050E780u);
}

} // namespace h2::impl
