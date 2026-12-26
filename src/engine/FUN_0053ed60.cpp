// FUN_0053ed60 -- 0x0053ED60 -- static-initialiser stub (ingamemap.cpp): register the exit handler 0x0053ED70 with the CRT (`atexit(0x53ED70)`): `push 0x53ed70 ; call 0x005A1CFE ; pop ecx ; ret`.
//
//   uint32_t __cdecl FUN_0053ed60(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x0053ED70);           // __cdecl (plain RET; the stub's own `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full (0 or -1) on its only path. No preload thunk needed.
// Same shape as FUN_00488640. Verified in the function lab (tests/lab/FUN_0053ed60.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_0053ed60() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x0053ED70u);
}

} // namespace h2::impl
