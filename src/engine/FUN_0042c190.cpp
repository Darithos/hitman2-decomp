// FUN_0042c190 -- 0x0042C190 -- pick one of two string-ish members of g_pSysInterface: the pointer returned for sys+0x1A0, unless that one starts with a 0 byte, then the one for sys+0x220.
//
//   uint32_t __cdecl FUN_0042c190(void);     // no arguments, no ECX read (`mov eax,[0x6A8C64]` first), plain RET; the only caller 0x0042C1D7 (`push ecx ; push esi` are its SEH frame, nothing is an argument)
//
//   sys = [0x006A8C64];                                           // global POINTER, used unchecked
//   p = 0x005B3060(sys + 0x1A0);                                  // __thiscall, no stack argument, RET 0: `mov eax,[ecx] ; ret`  (writes all of EAX)
//   if (*(uint8_t*)p != 0) return p;                              // `cmp byte ptr [eax],0 ; jnz ret`: EAX = p
//   return 0x005B3060([0x006A8C64] + 0x220);                      // the global is RE-READ; a TAIL JUMP (`jmp 0x005B3060`): EAX = that call's result
//
// Callee-EAX: 0x005B3060 is `mov eax,[ecx] ; ret`, one instruction that writes all of EAX, so a plain call keeps the full result (no preload thunk needed).
// Global read: 0x006A8C64 (pointer), twice, in the original's order (the second read is after the first call).
// Verified in the function lab (tests/lab/FUN_0042c190.cpp): the callee is mocked; the first mock call sometimes swaps the global to another block, proving the re-read. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __cdecl FUN_0042c190() {
    const uint8_t* const sys1 = static_cast<const uint8_t*>(h2::gp(0x006A8C64));
    const uint32_t p = h2::callThis<uint32_t>(0x005B3060, sys1 + 0x1A0);
    if (h2::rd<uint8_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(p)), 0) != 0u) return p;
    const uint8_t* const sys2 = static_cast<const uint8_t*>(h2::gp(0x006A8C64));
    return h2::callThis<uint32_t>(0x005B3060, sys2 + 0x220);
}

} // namespace h2::impl
