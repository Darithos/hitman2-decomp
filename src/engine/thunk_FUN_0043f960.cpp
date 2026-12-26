// ZGROUP vtable slot 111 (thunk to FUN_0043f960) -- 0x0042F6E0 -- tail-call thunk to 0x0043F960.
//
//   __thiscall form: uint32_t __thiscall thunk_FUN_0043f960(void* this, uint32_t a1);
//   jmp 0x0043F960   (a TAIL CALL: the callee's RET 4 is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x0043F960, self, a1);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 0043F960 starts `mov eax,[esp+4]` (EAX written first) and ends `jmp 0x0043C870` -> `jmp [vtable+0x4c]` (the pop count is the virtual slot-19 method's RET 4, taken from the reads of 0x0043BEA0/0x005AE2A0 and from 0x00442CE0 which calls 0x0043C870 with one pushed argument).
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/thunk_FUN_0043f960.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_0043f960(void* self, void* /*edx*/, uint32_t a1) {
    return h2::callThis<uint32_t>(0x0043F960, self, a1);
}

} // namespace h2::impl
