// FUN_00556190 -- 0x00556190 (saveinv.cpp, static-initialiser stub) -- register the exit handler 0x005561A0 with the CRT (`atexit(0x005561A0)`): `push 0x005561A0 ; call 0x005A1CFE ; pop ecx ; ret`.
//
//   uint32_t __cdecl FUN_00556190(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x005561A0);           // __cdecl (plain RET; the `pop ecx` removes the argument); the argument is the address of a function in .text
//
// Caller: a direct call from the neighbouring static-initialiser code (xref: one CALL, see the assignment); reached with no arguments.
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full on its only path (see FUN_00488640), no preload thunk needed.
// Verified in the function lab (tests/lab/FUN_00556190.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00556190() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x005561A0u);
}

} // namespace h2::impl
