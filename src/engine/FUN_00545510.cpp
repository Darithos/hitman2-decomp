// FUN_00545510 -- 0x00545510 -- static-initialiser stub: register the exit handler 0x00545520 with the CRT (`atexit(0x545520)`): `push 0x545520 ; call 0x005A1CFE ; pop ecx ; ret`. Reached by
// a call from the static-initialiser chain of ingamemenu.cpp (`call 0x00545510` at 0x005454B5).
//
//   uint32_t __cdecl FUN_00545510(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x00545520);           // __cdecl (plain RET; the caller's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_00545510.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00545510() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00545520u);
}

} // namespace h2::impl
