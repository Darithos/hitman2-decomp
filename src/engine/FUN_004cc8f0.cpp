// FUN_004cc8f0 -- 0x004CC8F0 -- static-initialiser tail stub of clothbundle.cpp: register the function 0x004CC900 with the CRT's atexit-style table (`push 0x004CC900 ; call 0x005A1CFE ; pop ecx ; ret`),
// i.e. the compiler-generated "run this destructor at exit" registration of a file-scope object. Reached by `jmp 0x004CC8F0` from the static initialiser (0x004CC895); no arguments.
//
//   uint32_t __cdecl FUN_004cc8f0(void);       // plain RET, no stack argument, ECX/EDX never read; EAX = the result of 0x005A1CFE (`neg eax ; sbb eax,eax ; neg eax ; dec eax`: all of EAX)
//
//   return 0x005A1CFE(0x004CC900);             // __cdecl, one argument (callee: plain `ret`, the stub pops it with `pop ecx`); the result stays in EAX
//
// Callee 0x005A1CFE writes all of EAX on its only path (`neg eax`/`sbb eax,eax`/`neg eax`/`dec eax`), so no EAX preload is needed. Size 12 (`push imm32` 5 + `call` 5 + `pop ecx` 1 + `ret` 1).
// Verified in the function lab (tests/lab/FUN_004cc8f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004cc8f0() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004CC900u);
}

} // namespace h2::impl
