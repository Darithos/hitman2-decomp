// FUN_004fcab0 -- 0x004FCAB0 -- static-initialiser stub: register the exit handler 0x004FCAC0 with the CRT (`atexit(0x4FCAC0)`): `push 0x4fcac0 ; call 0x005A1CFE ; pop ecx ; ret`.
//
//   uint32_t __cdecl FUN_004fcab0(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x004FCAC0);           // __cdecl (plain RET; the `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Caller: 0x004FCA55 (`call 0x004FCAB0`, the end of a static-initialiser thunk). Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in
// full on its only path.
// Verified in the function lab (tests/lab/FUN_004fcab0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004fcab0() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004FCAC0u);
}

} // namespace h2::impl
