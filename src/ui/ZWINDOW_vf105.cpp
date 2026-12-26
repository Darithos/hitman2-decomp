// ZWINDOW vtable slot 105 -- 0x004C4020 -- tail-call thunk to 0x0043F9A0.
//
//   __thiscall form: uint32_t __thiscall ZWINDOW_vf105(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);
//   mov dword ptr [esp+0x14],0 ; jmp 0x0043F9A0   (the 5th stack argument is overwritten with 0, then a TAIL CALL)
//   return h2::callThis<uint32_t>(0x0043F9A0, self, a1, a2, a3, a4, 0);
//
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 0043F9A0 (RET 0x14, 5 stack arguments) starts `mov eax,[esp+0x10]` (EAX written first) and ends `mov eax,edi`, so the result never depends on the entry EAX.
// The entry EAX is therefore not an input of the result and no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/ZWINDOW_vf105.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINDOW_vf105(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    return h2::callThis<uint32_t>(0x0043F9A0, self, a1, a2, a3, a4, 0);
}

} // namespace h2::impl
