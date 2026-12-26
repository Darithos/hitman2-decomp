// FUN_00595070 -- 0x00595070 -- (undercarriagecar.cpp) CRT static initializer: register the exit handler 0x00595080 with the CRT (`atexit(0x595080)`).
//
//   uint32_t __cdecl FUN_00595070(void);   // no arguments, plain RET; EAX = the result of 0x005A1CFE
//
//   push 0x595080 ; call 0x005A1CFE ; pop ecx ; ret       0x005A1CFE is __cdecl with one argument (plain RET, the caller pops: `pop ecx`);
//                                                         it ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax` so it writes ALL of EAX (0 or -1)
// Convention: nothing read from ECX or the stack (same shape as src/engine/FUN_00415b80.cpp), so a no-argument __cdecl function.
// EAX AT THE RET: the result of the call (`pop ecx` leaves EAX alone).
// Verified in the function lab (tests/lab/FUN_00595070.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00595070() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00595080u);
}

} // namespace h2::impl
