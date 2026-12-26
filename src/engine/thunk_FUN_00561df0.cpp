// thunk to FUN_00561df0 -- 0x00561AF0 -- tail-call thunk to 0x00561DF0.
//
//   __thiscall form: uint32_t __thiscall thunk_FUN_00561df0(void* this);
//   jmp 0x00561DF0   (a TAIL CALL: the callee's RET  is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x00561DF0, self);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 00561DF0 (plain RET) starts `mov eax,[0x6A8C64]` (EAX written first), so the result never depends on the entry EAX.
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/thunk_FUN_00561df0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_00561df0(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00561DF0, self);
}

} // namespace h2::impl
