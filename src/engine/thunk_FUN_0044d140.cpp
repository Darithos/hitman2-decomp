// thunk to FUN_0044d140 -- 0x0044D130 -- tail-call thunk to 0x0044D140.
//
//   __thiscall form: uint32_t __thiscall thunk_FUN_0044d140(void* this);
//   jmp 0x0044D140   (a TAIL CALL: the callee's RET  is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x0044D140, self);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 0044D140 (plain RET) starts `sub esp,0xc ... mov eax,ebp` (EAX written before any read), so the result never depends on the entry EAX.
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/thunk_FUN_0044d140.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_0044d140(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0044D140, self);
}

} // namespace h2::impl
