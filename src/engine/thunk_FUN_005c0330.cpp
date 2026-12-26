// thunk to FUN_005c0330 -- 0x005C0250 -- tail-call thunk to 0x005C0330.
//
//   __thiscall form: uint32_t __thiscall thunk_FUN_005c0330(void* this, uint32_t a1, uint32_t a2);
//   jmp 0x005C0330   (a TAIL CALL: the callee's RET 8 is this function's RET, its EAX is ours)
//   return h2::callThis<uint32_t>(0x005C0330, self, a1, a2);
//
// Callers (CopyDataBlock at 0x00463C1B, 0x00478209, 0x0050449F ...): `push 1; lea eax,[..]; push eax; mov ecx,edi; call 0x005C0250` = two stack arguments (an output pointer, a count): RET 8.
// EAX AT THE RET: the callee's result, unchanged. Callee-EAX check: 005C0330 (RET 8) writes EAX in its loop (`mov al,[ecx]` ... `movzx eax,al ; dec eax` / `xor eax,eax`) before every
// exit, so the result never depends on the entry EAX: no entryEax parameter / EAX thunk is needed.
// Verified in the function lab (tests/lab/thunk_FUN_005c0330.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall thunk_FUN_005c0330(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    return h2::callThis<uint32_t>(0x005C0330, self, a1, a2);
}

} // namespace h2::impl
