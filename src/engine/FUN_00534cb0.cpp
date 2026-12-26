// FUN_00534cb0 -- 0x00534CB0 (gfxhandler_hitman2.cpp; called from FUN_005315a0 at 0x00531685 and from MapActionStrings at 0x0056FA86) -- returns the ADDRESS of the .data object at
// 0x006913E4 (`mov eax,0x6913e4 ; ret`).
//
//   uint32_t __cdecl FUN_00534cb0(void);     // plain RET, no stack argument, ECX/EDX not read; EAX = 0x006913E4 (all of EAX: `mov eax,imm32`)
//
//   return 0x006913E4;                       // an address, not an access: nothing is read or written
//
// The convention follows from the asm (no register or stack input, plain RET: a caller that pushed something cleans it up itself).
// Verified in the function lab (tests/lab/FUN_00534cb0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __cdecl FUN_00534cb0() {
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(h2::gaddr(0x006913E4)));
}

} // namespace h2::impl
