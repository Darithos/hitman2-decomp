// FUN_0050d650 -- 0x0050D650 -- static-initialiser stub (zstl_stl_alloc.h, inline header code): register the exit handler 0x0050D660 with the CRT (`atexit(0x0050D660)`): `push 0x0050D660 ; call 0x005A1CFE ; pop ecx ; ret`.
//
//   uint32_t __cdecl FUN_0050d650(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x0050D660);    // __cdecl (plain RET; the stub's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_0050d650.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_0050d650() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x0050D660u);
}

} // namespace h2::impl
