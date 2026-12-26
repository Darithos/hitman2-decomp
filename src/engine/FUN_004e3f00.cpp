// FUN_004e3f00 -- 0x004E3F00 -- static-initialiser stub (particle3.cpp): register the exit handler 0x004E3F10 with the CRT (`atexit(0x004E3F10)`): `push 0x004E3F10 ; call 0x005A1CFE ; pop ecx ; ret`.
// Reached by a call or data reference (static-initialiser table); no arguments.
//
//   uint32_t __cdecl FUN_004e3f00(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x004E3F10);    // __cdecl (plain RET; the stub's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004e3f00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004e3f00() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004E3F10u);
}

} // namespace h2::impl
