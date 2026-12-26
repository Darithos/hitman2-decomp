// FUN_00428640 -- 0x00428640 -- `mov ecx,[ecx] ; jmp 0x005B0880`: forward to the method of the object stored in this+0 (the pool's free-range list: 0x005B0880 takes (a1, a2) and
// reserves the range [a1, a1+a2); caller FUN_00427410 0x00427464: `mov ecx,[ebx+0x14] ; push 0x70 ; push edi-ebp ; call`).
//
//   uint32_t __thiscall FUN_00428640(void* this, uint32_t a1, uint32_t a2);   // RET 8 (the jump target ends in `ret 8`); EAX = the target's EAX
//
//   return 0x005B0880(this->[0], a1, a2);          // tail jump in the original: our caller's two stack arguments stay where they are and the target pops them
//
// EAX: the target writes EAX from its very first instructions (`mov eax,[esp+0xc]`) and ends in `mov al,1` / `xor al,al` (the upper 24 bits are whatever it left there), so its EAX never
// depends on the EAX we were entered with: no entryEax needed. `return callThis<uint32_t>` hands that full EAX back (the compiler keeps the call result in EAX and returns it as is).
// Not a computed jump (R9 does not apply): a fixed `jmp 0x005B0880`, resolved through h2::callThis so the lab can mock the target.
// Verified in the function lab (tests/lab/FUN_00428640.cpp); the target 0x005B0880 is a mock with `RET 8`. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00428640(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    return h2::callThis<uint32_t>(0x005B0880, h2::rdp(self, 0), a1, a2);
}

} // namespace h2::impl
