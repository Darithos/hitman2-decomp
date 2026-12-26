// FUN_004fb310 -- 0x004FB310 -- static-initialiser stub (sysmemnew.h): register the exit handler 0x004FB320 with the CRT (`atexit(0x004FB320)`): `push 0x004FB320 ; call 0x005A1CFE ; pop ecx ; ret`.
// Reached by a `call` from CRT-init code (xref checked where one exists); runs once at start-up.
//
//   uint32_t __cdecl FUN_004fb310(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x004FB320);    // __cdecl (plain RET; the stub's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004fb310.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004fb310() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004FB320u);
}

} // namespace h2::impl
