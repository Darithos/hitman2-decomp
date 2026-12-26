// FUN_00472820 -- 0x00472820 -- static-initialiser stub: register the exit handler 0x00472830 with the CRT (`atexit(0x472830)`): `push 0x472830 ; call 0x005A1CFE ; pop ecx ; ret`.
//
//   uint32_t __cdecl FUN_00472820(void);     // plain RET, no stack argument, ECX/EDX not read (reached by the tail jump `jmp` at 0x004727E5, the end of a static-initialiser thunk); EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x00472830);           // __cdecl (plain RET; the `pop ecx` removes the argument)
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_00472820.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00472820() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00472830u);
}

} // namespace h2::impl
