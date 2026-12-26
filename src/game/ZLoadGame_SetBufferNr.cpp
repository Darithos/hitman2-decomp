// ZLoadGame/ZLoadGame_SetBufferNr -- 0x0042B9D0 -- the argument is incremented in place on the stack, then `jmp 0x0042B9E0` (RET 4): the callee gets this and param_1 + 1.
//
//   uint32_t __thiscall ZLoadGame_SetBufferNr(ZLoadGame* this, uint32_t a1);   // RET 0x4; EAX = the callee's EAX
//
//   mov eax,[esp+4]
//   inc eax
//   mov [esp+4],eax
//   jmp 0x0042B9E0
//   (a TAIL CALL: the callee's RET is this function's RET, its EAX is ours)
//   return callThis(0x0042B9E0, self, a1 + 1u);
//
// EAX AT THE RET: 0x0042B9E0 starts with `xor eax,eax` (so the `mov eax,[esp+4]; inc eax` value is dead); every path writes EAX: no entryEax needed.
// Verified in the function lab (tests/lab/ZLoadGame_SetBufferNr.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLoadGame_SetBufferNr(void* self, void* /*edx*/, uint32_t a1) {
    return h2::callThis<uint32_t>(0x0042B9E0, self, a1 + 1u);
}

} // namespace h2::impl
