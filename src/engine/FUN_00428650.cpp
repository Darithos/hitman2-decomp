// FUN_00428650 -- 0x00428650 -- `align a2 up to 16, ecx = [ecx], jmp 0x005B06D0`: give a range back to the pool's free-range list (0x005B06D0 = ZOffsetAlloc::Free(a1, a2), `RET 8`).
// Only caller: the tail jump at 0x0042867B in FUN_00428670.
//
//   uint32_t __thiscall FUN_00428650(void* this, uint32_t a1, uint32_t a2);   // RET 8 (the jump target ends in `ret 8`); EAX = the target's EAX
//
//   a2 = (a2 + 0xF) & 0xFFFFFFF0;                  // written back into the stack slot [esp+8] in the original, the target reads it there
//   return 0x005B06D0(this->[0], a1, a2);           // tail jump
//
// EAX: the original loads EAX with the aligned value (`mov eax,[esp+8] ... and eax,~0xF`) and jumps; the target writes EAX again before every `ret` (its first write is `lea eax,[ebx+edi]`),
// so its EAX does not depend on the one at the jump. `return callThis<uint32_t>` returns that full EAX. Not a computed jump (R9 does not apply).
// Verified in the function lab (tests/lab/FUN_00428650.cpp); the target 0x005B06D0 is a mock with `RET 8` that sometimes returns its entry EAX (the aligned a2). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00428650(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    const uint32_t aligned = (a2 + 0xFu) & 0xFFFFFFF0u;
    return h2::callThis<uint32_t>(0x005B06D0, h2::rdp(self, 0), a1, aligned);
}

} // namespace h2::impl
