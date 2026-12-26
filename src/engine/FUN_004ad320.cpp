// FUN_004ad320 -- 0x004AD320 -- CRT static initializer: register the exit handler 0x004AD330 with the CRT (`atexit(0x004AD330)`).
//
//   uint32_t __cdecl FUN_004ad320(void);   // no arguments, plain RET; EAX = the result of 0x005A1CFE
//
//   push 0x004AD330 ; call 0x005A1CFE ; pop ecx ; ret        0x005A1CFE is __cdecl with one argument (plain RET, the caller pops: `pop ecx`);
//                                                          it ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax` so it writes ALL of EAX (0 or -1)
// Convention: nothing read from ECX or the stack; the only caller is 0x004AD2C5 (`call 0x004AD2D0 ; jmp 0x004AD320`, a tail jump from a static-init stub), so a no-argument __cdecl function.
// EAX AT THE RET: the result of the call (`pop ecx` leaves EAX alone).
// Verified in the function lab (tests/lab/FUN_004ad320.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004ad320() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004AD330u);
}

} // namespace h2::impl
