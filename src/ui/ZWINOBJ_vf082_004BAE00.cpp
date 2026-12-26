// ZWINOBJ vtable slot 82 (variant at 0x004BAE00) -- 0x004BAE00 -- tail-call thunk to 0x004B9850.
//
//   __thiscall form: uint32_t __thiscall ZWINOBJ_vf082_004BAE00(void* this);
//   jmp 0x004B9850   (a TAIL CALL: the callee's RET  is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x004B9850, self);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 004B9850 is `sub esp,0x24 ... ret` (plain RET); its first instruction sequence writes EAX (mov eax,[0x6A8C64]) before any read, so its result never depends on the EAX it is entered with.
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/ZWINOBJ_vf082_004BAE00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINOBJ_vf082_004BAE00(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x004B9850, self);
}

} // namespace h2::impl
