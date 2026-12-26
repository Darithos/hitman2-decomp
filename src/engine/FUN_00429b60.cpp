// FUN_00429b60 -- 0x00429B60 -- single-element insert helper: call 0x00429B90 with a one-element array and report whether exactly one element was taken (callers: 0x004297B1,
// FUN_00429DA0 0x00429F2A: `mov ecx,esi ; push ... ; call`; ECX is handed on to the callee unchanged).
//
//   uint32_t __thiscall FUN_00429b60(void* this, uint32_t a1, uint32_t a2);       // RET 8; EAX = 0 or 1, all of EAX
//
//   n = 0x00429B90(this, a1, &a2, 1);                          // __thiscall, RET 12; &a2 is the address of OUR OWN stack argument slot (`lea edx,[esp+0xC]`): an array of one dword
//   return n == 1;                                             // `dec eax ; neg eax ; sbb eax,eax ; inc eax` -> exactly 0 or 1 in the whole register
//
// The callee writes all of EAX on every path (read in its asm), and its result is compared in full (`dec eax`): no partial-EAX issue. The callee only READS the array through the pointer.
// Verified in the function lab (tests/lab/FUN_00429b60.cpp): the mock logs the value behind the pointer (a stack address would differ between the two runs). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00429b60(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t n = h2::callThis<uint32_t>(0x00429B90, self, a1, &a2, 1u);
    return n == 1u ? 1u : 0u;
}

} // namespace h2::impl
