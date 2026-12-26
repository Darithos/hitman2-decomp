// ZWINOBJ vtable slot 55 -- 0x004C1050 -- tail-call thunk to 0x004BA910.
//
//   __thiscall form: uint32_t __thiscall ZWINOBJ_vf055(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);
//   jmp 0x004BA910   (a TAIL CALL: the callee's RET 16 is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x004BA910, self, a1, a2, a3, a4);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 004BA910 (RET 0x10, 4 stack arguments) begins `sub esp,0x3c ... mov eax,[esi+0x40]`: EAX is written before any read, so the result never depends on the entry EAX.
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/ZWINOBJ_vf055.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINOBJ_vf055(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    return h2::callThis<uint32_t>(0x004BA910, self, a1, a2, a3, a4);
}

} // namespace h2::impl
