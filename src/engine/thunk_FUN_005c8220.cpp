// thunk to FUN_005c8220 -- 0x005C82D0 -- tail-call thunk to 0x005C8220.
//
//   __thiscall form: uint32_t __thiscall thunk_FUN_005c8220(void* this, uint32_t a1, uint32_t a2, uint32_t a3);
//   jmp 0x005C8220   (a TAIL CALL: the callee's RET 0xC is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x005C8220, self, a1, a2, a3);
//
// Callers (CalcDynamicLineColiRecur 0x004562D3, CalcDynamicLineColi 0x00456496): three pushes then `mov ecx,esi; call 0x005C82D0` = three stack arguments: RET 0xC.
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 005C8220 (RET 0xC) starts `sub esp,0x18; mov eax,[esp+0x20]` (EAX written first) and ends with the result of its
// `call 0x005C74F0`, so the result never depends on the entry EAX: no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/thunk_FUN_005c8220.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_005c8220(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3) {
    return h2::callThis<uint32_t>(0x005C8220, self, a1, a2, a3);
}

} // namespace h2::impl
