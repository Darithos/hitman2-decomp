// FUN_004bc870 -- 0x004BC870 -- static-initialiser stub (sysmemnew.h): register the exit handler 0x004BC880 with the CRT (`atexit(0x004BC880)`): `push 0x004BC880 ; call 0x005A1CFE ; pop ecx ; ret`.
// Runs at CRT init in the game (reached through the CRT initialiser table / a static-initialiser thunk).
//
//   uint32_t __cdecl FUN_004bc870(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x004BC880);    // __cdecl (plain RET; the stub's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004bc870.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004bc870() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004BC880u);
}

} // namespace h2::impl
