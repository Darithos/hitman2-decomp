// FUN_00488640 -- 0x00488640 -- register the exit handler 0x00488650 with the CRT (`atexit(0x488650)`): `push 0x488650 ; call 0x005A1CFE ; pop ecx ; ret`. Reached by a tail jump
// (`jmp 0x00488640` at 0x004885E5, the end of a static-initialiser thunk).
//
//   uint32_t __cdecl FUN_00488640(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x00488650);           // __cdecl (plain RET; the caller's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_00488640.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00488640() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00488650u);
}

} // namespace h2::impl
