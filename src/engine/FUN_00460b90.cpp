// FUN_00460b90 -- 0x00460B90 -- register the exit handler 0x00460BA0 with the CRT (`atexit(0x460BA0)`): `push 0x460BA0 ; call 0x005A1CFE ; pop ecx ; ret`. Reached by a tail jump
// (`jmp 0x00460B90` at 0x00460B35, the end of a static-initialiser thunk).
//
//   uint32_t __cdecl FUN_00460b90(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x00460BA0);           // __cdecl (plain RET; the `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_00460b90.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00460b90() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00460BA0u);
}

} // namespace h2::impl
