// thunk to FUN_005b3fd0 -- 0x005B4070 -- tail-call thunk to 0x005B3FD0.
//
//   __thiscall form: uint32_t __thiscall thunk_FUN_005b3fd0(void* this);
//   jmp 0x005B3FD0   (a TAIL CALL: the callee's plain RET is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x005B3FD0, self);
//
// Callers (0x005B5DA4, 0x005B4689): `lea ecx,[edi+4] / mov ecx,ebx ; call 0x005B4070` with nothing pushed: __thiscall, no stack argument. (The target's "deepest stack read [esp+0x10]" is its
// own `sub esp,0xC` frame plus four pushes.)
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 005B3FD0 (plain RET) leaves its loop only through `mov eax,[ebp]` at the loop head (EAX written before every exit), so
// the result never depends on the entry EAX: no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/thunk_FUN_005b3fd0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_005b3fd0(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x005B3FD0, self);
}

} // namespace h2::impl
