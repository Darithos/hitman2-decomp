// ZTreeGroup vtable slot 82 (thunk to FUN_00455700) -- 0x0044EE60 -- tail-call thunk to 0x00455700.
//
//   __thiscall form: uint32_t __thiscall thunk_FUN_00455700(void* this);
//   jmp 0x00455700   (a TAIL CALL: the callee's RET  is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x00455700, self);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 00455700 (plain RET, SEH frame) starts `mov eax,fs:[0]` (EAX written first), so the result never depends on the entry EAX.
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/thunk_FUN_00455700.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_00455700(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00455700, self);
}

} // namespace h2::impl
