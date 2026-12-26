// FUN_004d8200 -- 0x004D8200 -- CRT static initializer: register the exit handler 0x004D8210 with the CRT (`atexit(0x004D8210)`).
//
//   uint32_t __cdecl FUN_004d8200(void);   // no arguments, plain RET; EAX = the result of 0x005A1CFE
//
//   push 0x004D8210 ; call 0x005A1CFE ; pop ecx ; ret        0x005A1CFE is __cdecl with one argument (plain RET, the caller pops: `pop ecx`);
//                                                          it ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax` so it writes ALL of EAX (0 or -1)
// Convention: nothing read from ECX or the stack; the only reference is the `jmp 0x004D8200` at 0x004D81A5, the second half of a CRT static-initializer stub (`call .. ; jmp ..`, as for FUN_00415b80), so a no-argument __cdecl function.
// EAX AT THE RET: the result of the call (`pop ecx` leaves EAX alone). Same shape as FUN_00415b80.
// Verified in the function lab (tests/lab/FUN_004d8200.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004d8200() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004D8210u);
}

} // namespace h2::impl
