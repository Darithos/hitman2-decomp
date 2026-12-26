// ZLIGHT vtable slot 111 (thunk to FUN_00442ce0) -- 0x0043A2E0 -- tail-call thunk to 0x00442CE0.
//
//   __thiscall form: uint32_t __thiscall thunk_FUN_00442ce0(void* this, uint32_t a1);
//   jmp 0x00442CE0   (a TAIL CALL: the callee's RET 4 is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x00442CE0, self, a1);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 00442CE0 (RET 4, one stack argument) starts `mov eax,[esp+4]` (EAX written first), so the result never depends on the entry EAX.
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/thunk_FUN_00442ce0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_00442ce0(void* self, void* /*edx*/, uint32_t a1) {
    return h2::callThis<uint32_t>(0x00442CE0, self, a1);
}

} // namespace h2::impl
