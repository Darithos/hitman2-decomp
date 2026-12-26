// FUN_0054ce70 -- 0x0054CE70 -- static-initialiser stub: register the exit handler 0x0054CE80 with the CRT (`atexit(0x0054CE80)`): `push 0x0054CE80 ; call 0x005A1CFE ; pop ecx ; ret`.
// Reached only through the static-initialiser table / a data pointer (no direct caller); source file mainmenu.cpp (by the assignment).
//
//   uint32_t __cdecl FUN_0054ce70(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x0054CE80);         // __cdecl (plain RET; the `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_0054ce70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_0054ce70() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x0054CE80u);
}

} // namespace h2::impl
