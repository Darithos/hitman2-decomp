// FUN_0046f970 -- 0x0046F970 -- static-initialiser stub: register the exit handler 0x0046F980 with the CRT (`atexit(0x0046F980)`): `push 0x46F980 ; call 0x005A1CFE ; pop ecx ; ret`.
// Reached by a tail jump (`jmp 0x0046F970` at 0x0046F935, the end of a static-initialiser thunk). The handler 0x0046F980 is `mov ecx,0x6AB8D4 ; jmp 0x0042C800`.
//
//   uint32_t __cdecl FUN_0046f970(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x0046F980);           // __cdecl (plain RET; the caller's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_0046f970.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_0046f970() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x0046F980u);
}

} // namespace h2::impl
