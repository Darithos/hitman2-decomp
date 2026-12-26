// FUN_004c3f20 -- 0x004C3F20 -- static-initialiser stub (zttfont.cpp): register the exit handler 0x004C3F30 with the CRT (`atexit(0x004C3F30)`): `push 0x004C3F30 ; call 0x005A1CFE ; pop ecx ; ret`.
// No direct caller of its own is needed for the shape: it is a 12-byte `__cdecl` stub, the shape of FUN_0054ccf0 (the callers are static-initialiser thunks).
//
//   uint32_t __cdecl FUN_004c3f20(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = the result of 0x005A1CFE (all of EAX)
//
//   return 0x005A1CFE(0x004C3F30);    // __cdecl (plain RET; the stub's `pop ecx` removes the argument), the argument is the address of a function in .text
//
// Callee-EAX: 0x005A1CFE ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax ; ret`: EAX is written in full on its only path. No preload thunk needed.
// Verified in the function lab (tests/lab/FUN_004c3f20.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004c3f20() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004C3F30u);
}

} // namespace h2::impl
