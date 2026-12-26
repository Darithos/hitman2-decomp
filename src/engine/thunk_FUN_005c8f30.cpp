// thunk to FUN_005c8f30 -- 0x005C8DA0 -- tail-call thunk to 0x005C8F30.
//
//   __thiscall form: uint32_t __thiscall thunk_FUN_005c8f30(void* this, uint32_t a1, uint32_t a2, uint32_t a3);
//   jmp 0x005C8F30   (a TAIL CALL: the callee's RET 12 is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x005C8F30, self, a1, a2, a3);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 005C8F30 (RET 0xC, 3 stack arguments) starts `sub esp,0x18; mov eax,[esp+0x20]` (EAX written first), so the result never depends on the entry EAX.
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/thunk_FUN_005c8f30.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_005c8f30(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    return h2::callThis<uint32_t>(0x005C8F30, self, a1, a2, a3);
}

} // namespace h2::impl
