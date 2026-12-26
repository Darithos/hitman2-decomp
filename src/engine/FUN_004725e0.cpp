// FUN_004725e0 -- 0x004725E0 -- register the exit handler 0x004725F0 with the CRT (`atexit(0x004725F0)`): `push 0x004725F0 ; call 0x005A1CFE ; pop ecx ; ret`. A static-initialiser stub
// (reached by `call 0x004725E0` from the initialiser thunk that precedes it).
//
//   uint32_t __cdecl FUN_004725e0(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x004725F0);           // __cdecl (plain RET; the `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callers: one direct caller (the initialiser thunk right before it), no stack argument pushed, no ECX load.
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004725e0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004725e0() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004725F0u);
}

} // namespace h2::impl
