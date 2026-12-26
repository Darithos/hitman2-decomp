// FUN_004d3a70 -- 0x004D3A70 -- static-initialiser stub (elevator/geometrytoggle area): register the exit handler 0x004D3A80 with the CRT (`atexit(0x004D3A80)`): `push 0x004D3A80 ; call 0x005A1CFE ; pop ecx ; ret`.
// Reached by a `call` at its static-initialiser thunk (xref: one UNCONDITIONAL_CALL, no vtable use).
//
//   uint32_t __cdecl FUN_004d3a70(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x004D3A80);    // __cdecl (plain RET; the stub's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004d3a70.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004d3a70() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004D3A80u);
}

} // namespace h2::impl
