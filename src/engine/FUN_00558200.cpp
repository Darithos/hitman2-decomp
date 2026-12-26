// FUN_00558200 -- 0x00558200 -- static-initialiser stub (saveloadmenups2.cpp): register the exit handler 0x00558210 with the CRT, `push 0x558210 ; call 0x005A1CFE ; pop ecx ; ret`
// (`atexit(0x558210)`). Called as `call 0x00558200` from FUN_00558190-ish code at 0x005581A5 (an initialiser chain).
//
//   uint32_t __cdecl FUN_00558200(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x00558210);           // __cdecl (plain RET; the `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path (same finding as FUN_00488640). No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_00558200.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00558200() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00558210u);
}

} // namespace h2::impl
