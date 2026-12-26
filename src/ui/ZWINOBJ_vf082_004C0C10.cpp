// ZWINOBJ vtable slot 82 (variant at 0x004C0C10) -- 0x004C0C10 -- tail-call thunk to 0x004BAE00.
//
//   __thiscall form: uint32_t __thiscall ZWINOBJ_vf082_004C0C10(void* this);
//   jmp 0x004BAE00   (a TAIL CALL: the callee's RET  is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x004BAE00, self);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 004BAE00 is itself a one-instruction `jmp 0x004B9850` thunk (verified separately in ZWINOBJ_vf082_004BAE00); 004B9850 writes EAX (mov eax,[0x6A8C64]) before any read, so the result never depends on the entry EAX.
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/ZWINOBJ_vf082_004C0C10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINOBJ_vf082_004C0C10(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x004BAE00, self);
}

} // namespace h2::impl
