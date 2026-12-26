// FUN_0047ff40 -- 0x0047FF40 -- register the exit handler 0x0047FF50 with the CRT (`atexit(0x47FF50)`): `push 0x47ff50 ; call 0x005A1CFE ; pop ecx ; ret`. Reached by a tail jump
// (`jmp 0x0047FF40` at 0x0047FF05, the end of a static-initialiser thunk).
//
//   uint32_t __cdecl FUN_0047ff40(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x0047FF50);           // __cdecl (plain RET; the caller's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_0047ff40.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_0047ff40() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x0047FF50u);
}

} // namespace h2::impl
