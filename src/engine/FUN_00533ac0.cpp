// FUN_00533ac0 -- 0x00533AC0 -- static-initialiser stub (classinfo.h): register the exit handler 0x00533AD0 with the CRT (`atexit(0x00533AD0)`): `push 0x00533AD0 ; call 0x005A1CFE ; pop ecx ; ret`.
// Runs at CRT init in the game (reached through the CRT initialiser table / a static-initialiser thunk).
//
//   uint32_t __cdecl FUN_00533ac0(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x00533AD0);    // __cdecl (plain RET; the stub's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_00533ac0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00533ac0() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00533AD0u);
}

} // namespace h2::impl
