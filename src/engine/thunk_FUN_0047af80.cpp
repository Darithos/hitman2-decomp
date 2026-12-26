// thunk to FUN_0047af80 -- 0x0047AF50 -- tail-call thunk to 0x0047AF80.
//
//   __thiscall form: uint32_t __thiscall thunk_FUN_0047af80(void* this);
//   jmp 0x0047AF80   (a TAIL CALL: the callee's RET  is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x0047AF80, self);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 0047AF80 (plain RET) ends with the result of its last call 0x0047B030, which writes EAX on every path (mov eax,[esp+4] first); the result never depends on the entry EAX.
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/thunk_FUN_0047af80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_0047af80(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0047AF80, self);
}

} // namespace h2::impl
