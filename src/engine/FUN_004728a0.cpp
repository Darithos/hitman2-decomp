// FUN_004728a0 -- 0x004728A0 -- register the exit handler 0x004728B0 with the CRT (`atexit(0x004728B0)`): `push 0x004728B0 ; call 0x005A1CFE ; pop ecx ; ret`. A static-initialiser stub
// (called once at start-up from 0x00472845).
//
//   uint32_t __cdecl FUN_004728a0(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x004728B0);           // __cdecl (plain RET; the caller's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004728a0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004728a0() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004728B0U);
}

} // namespace h2::impl
