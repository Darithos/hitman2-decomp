// thunk to FUN_004c1120 -- 0x004C1110 -- tail-call thunk to 0x004C1120.
//
//   __thiscall form: uint32_t __thiscall thunk_FUN_004c1120(void* this);
//   jmp 0x004C1120   (a TAIL CALL: the callee's RET  is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x004C1120, self);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 004C1120 (plain RET) writes EAX (mov eax,[esi]) before any read, so the result never depends on the entry EAX.
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/thunk_FUN_004c1120.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_004c1120(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x004C1120, self);
}

} // namespace h2::impl
