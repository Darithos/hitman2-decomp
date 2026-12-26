// FUN_0046f6d0 -- 0x0046F6D0 -- static-initialiser stub: register the exit handler 0x0046F6E0 with the CRT (`atexit(0x0046F6E0)`): `push 0x46F6E0 ; call 0x005A1CFE ; pop ecx ; ret`.
// Called from the static-initialiser chain at 0x0046F695 (`call 0x0046F6D0`).
//
//   uint32_t __cdecl FUN_0046f6d0(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x0046F6E0);           // __cdecl (plain RET; the `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_0046f6d0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_0046f6d0() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x0046F6E0u);
}

} // namespace h2::impl
