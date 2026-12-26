// FUN_00551e10 -- 0x00551E10 -- register the exit handler 0x00551E20 with the CRT (`atexit(0x551E20)`): `push 0x551e20 ; call 0x005A1CFE ; pop ecx ; ret`. A static-initialiser stub of
// optionsmenu.cpp, reached by the unconditional call at 0x00551DB5.
//
//   uint32_t __cdecl FUN_00551e10(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x00551E20);           // __cdecl (plain RET; the caller's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_00551e10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00551e10() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00551E20u);
}

} // namespace h2::impl
