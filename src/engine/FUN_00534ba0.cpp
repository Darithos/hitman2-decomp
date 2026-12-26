// FUN_00534ba0 -- 0x00534BA0 (gfxhandler_hitman2.cpp) -- static-initialiser stub: register the exit handler 0x00534BB0 with the CRT (`atexit(0x534BB0)`): `push 0x534bb0 ; call 0x005A1CFE ;
// pop ecx ; ret`. Called from 0x00534B45 (a static-initialiser table walker; no register or stack arguments).
//
//   uint32_t __cdecl FUN_00534ba0(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x00534BB0);           // __cdecl (plain RET; the caller's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed
// (same callee as src/engine/FUN_00488640.cpp).
// Verified in the function lab (tests/lab/FUN_00534ba0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00534ba0() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00534BB0u);
}

} // namespace h2::impl
