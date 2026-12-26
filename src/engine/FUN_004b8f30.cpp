// FUN_004b8f30 -- 0x004B8F30 -- CRT static initializer: register the exit handler 0x004B8F40 with the CRT (`atexit(0x004B8F40)`).
//
//   uint32_t __cdecl FUN_004b8f30(void);   // no arguments, plain RET; EAX = the result of 0x005A1CFE
//
//   push 0x4B8F40 ; call 0x005A1CFE ; pop ecx ; ret        0x005A1CFE is __cdecl with one argument (plain RET, the caller pops: `pop ecx`);
//                                                          it ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax` so it writes ALL of EAX (0 or -1)
// Convention: nothing read from ECX or the stack; the only reference is a `jmp` from the CRT initializer thunk (`call X ; jmp 0x004B8F30`), so a no-argument __cdecl function.
// EAX AT THE RET: the result of the call (`pop ecx` leaves EAX alone).
// Verified in the function lab (tests/lab/FUN_004b8f30.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_004b8f30() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x004B8F40u);
}

} // namespace h2::impl
