// FUN_00401040 -- 0x00401040 -- always returns 1: `xor eax,eax ; inc eax ; ret` (a stub that says "yes").
//
//   uint32_t __cdecl FUN_00401040(void);                            // plain RET, no argument; ECX/EDX are not read (only caller: FUN_00401000 at 0x0040100B / 0x0040101D, `call` then `test al,al`)
//
//   return 1;                                                        // EAX = 1 in full (xor + inc), not just AL
//
// Verified in the function lab (tests/lab/FUN_00401040.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __cdecl FUN_00401040() {
    return 1u;
}

} // namespace h2::impl
