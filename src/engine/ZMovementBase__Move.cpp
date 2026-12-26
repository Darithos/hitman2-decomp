// ZMovementBase__Move -- 0x0052B100 -- a 5-byte tail-jump thunk: `jmp 0x00458350` (ZMovementBaseMove::Move, 5 stack arguments, RET 0x14). Vtable-only caller (0x006467F8, 0x00659740).
//
//   uint32_t __thiscall ZMovementBase__Move(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);     // RET 0x14 (the target's RET 0x14 pops the five arguments)
//
// jmp 0x00458350                              ; tail jump: the target's `ret 0x14` returns to OUR caller
//
// Arity from the target's own asm (`ret 0x14`; it reads [esp+4] .. [esp+0x14] and passes them on to two virtual slots), not from a caller. The arguments are passed as raw dwords (floats keep
// their bit patterns). Callee-EAX check: the target writes EAX (`mov eax,[esi]`) before any path returns, so the result never depends on the entry EAX: no entryEax needed.
// Verified in the function lab (tests/lab/ZMovementBase__Move.cpp): the target is mocked at the jmp site; ECX, the five arguments and the full EAX are compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZMovementBase__Move(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    return h2::callThis<uint32_t>(0x00458350, self, a1, a2, a3, a4, a5);
}

} // namespace h2::impl
