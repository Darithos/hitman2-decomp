// FUN_004adfb0 -- 0x004ADFB0 -- static-initialiser stub: register the exit handler 0x004ADFC0 with the CRT (`atexit(0x004ADFC0)`): `push 0x4ADFC0 ; call 0x005A1CFE ; pop ecx ; ret`.
// Reached by a tail jump (`jmp 0x004ADFB0` at 0x004ADF55, the end of a static-initialiser thunk). The handler 0x004ADFC0 starts `mov ecx,0x6AD4B0`.
//
//   uint32_t __cdecl FUN_004adfb0(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x004ADFC0);           // __cdecl (plain RET; the caller's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004adfb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004adfb0() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004ADFC0u);
}

} // namespace h2::impl
