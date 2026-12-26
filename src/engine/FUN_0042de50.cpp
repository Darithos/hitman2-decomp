// FUN_0042de50 -- 0x0042DE50 -- CRT static initializer: register the exit handler 0x0042DE60 with the CRT (`atexit(0x0042DE60)`).
//
//   uint32_t __cdecl FUN_0042de50(void);   // no arguments, plain RET; EAX = the result of 0x005A1CFE
//
//   push 0x0042DE60 ; call 0x005A1CFE ; pop ecx ; ret        0x005A1CFE is __cdecl with one argument (plain RET, the caller pops: `pop ecx`);
//                                                      it ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax` so it writes ALL of EAX (0 or -1)
// Convention: nothing read from ECX or the stack. The only caller is the static-initializer chain (`call <ctor-registrar> ; jmp 0x0042DE50`, e.g. the same shape as 0x00415B50 -> 0x00415B80),
// so a no-argument __cdecl function; same shape as the verified FUN_00415b80.
// EAX AT THE RET: the result of the call (`pop ecx` leaves EAX alone).
// Verified in the function lab (tests/lab/FUN_0042de50.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_0042de50() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x0042DE60u);
}

} // namespace h2::impl
