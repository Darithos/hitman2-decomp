// ZLNKOBJ vtable slot 194 (thunk to FUN_0047e380) -- 0x0045EC80 -- tail-call thunk to 0x0047E380.
//
//   __thiscall form: uint32_t __thiscall thunk_FUN_0047e380(void* this);
//   jmp 0x0047E380   (a TAIL CALL: the callee's RET  is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x0047E380, self);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 0047E380 (plain RET) writes EAX (mov eax,[esi+0x20]) before any read, so the result never depends on the entry EAX.
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/thunk_FUN_0047e380.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_0047e380(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0047E380, self);
}

} // namespace h2::impl
