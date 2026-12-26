// FUN_004ef260 -- 0x004EF260 -- static-initialiser stub (classinfo.h, emitted into a class's object file): register the exit handler 0x004EF270 with the CRT (`atexit(0x004EF270)`): `push 0x004EF270 ; call 0x005A1CFE ; pop ecx ; ret`.
// Runs at CRT init in the game; no direct caller needed (reached from a static-initialiser table).
//
//   uint32_t __cdecl FUN_004ef260(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x004EF270);    // __cdecl (plain RET; the stub's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004ef260.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004ef260() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004EF270u);
}

} // namespace h2::impl
