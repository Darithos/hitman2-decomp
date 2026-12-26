// FUN_004727c0 -- 0x004727C0 -- static-initialiser stub: register the exit handler 0x004727D0 with the CRT (`atexit(0x004727D0)`): `push 0x4727D0 ; call 0x005A1CFE ; pop ecx ; ret`.
// Reached by a tail jump (`jmp 0x004727C0` at 0x00472785, the end of a static-initialiser thunk). The handler 0x004727D0 starts `mov ecx,0x6ABADC`.
//
//   uint32_t __cdecl FUN_004727c0(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x004727D0);           // __cdecl (plain RET; the caller's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004727c0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004727c0() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004727D0u);
}

} // namespace h2::impl
