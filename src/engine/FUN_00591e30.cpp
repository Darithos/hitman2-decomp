// FUN_00591e30 -- 0x00591E30 -- (car.cpp) CRT static initializer: register the exit handler 0x00591E40 with the CRT (`atexit(0x591E40)`).
//
//   uint32_t __cdecl FUN_00591e30(void);   // no arguments, plain RET; EAX = the result of 0x005A1CFE
//
//   push 0x591E40 ; call 0x005A1CFE ; pop ecx ; ret       0x005A1CFE is __cdecl with one argument (plain RET, the caller pops: `pop ecx`);
//                                                         it ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax` so it writes ALL of EAX (0 or -1)
// Convention: nothing read from ECX or the stack (same shape as src/engine/FUN_00415b80.cpp), so a no-argument __cdecl function.
// EAX AT THE RET: the result of the call (`pop ecx` leaves EAX alone).
// Verified in the function lab (tests/lab/FUN_00591e30.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00591e30() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00591E40u);
}

} // namespace h2::impl
