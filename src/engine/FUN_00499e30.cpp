// FUN_00499e30 -- 0x00499E30 -- CRT static initializer: register the exit handler 0x00499E40 with the CRT (`atexit(0x00499E40)`).
//
//   uint32_t __cdecl FUN_00499e30(void);   // no arguments, plain RET; EAX = the result of 0x005A1CFE
//
//   push 0x499e40 ; call 0x005A1CFE ; pop ecx ; ret        0x005A1CFE is __cdecl with one argument (plain RET, the caller pops: `pop ecx`);
//                                                          it ends `neg eax ; sbb eax,eax ; pop ecx ; neg eax ; dec eax` so it writes ALL of EAX (0 or -1)
// Convention: nothing read from ECX or the stack; the only reference is a tail `jmp 0x00499E30` at 0x00499DD5 (`call <ctor> ; jmp 0x00499E30`, a CRT init stub), so a no-argument __cdecl function.
// EAX AT THE RET: the result of the call (`pop ecx` leaves EAX alone).
// Verified in the function lab (tests/lab/FUN_00499e30.cpp), the callee mocked. Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_00499e30() {
    return h2::callCdecl<uint32_t>(0x005A1CFE, 0x00499E40u);
}

} // namespace h2::impl
