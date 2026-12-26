// ZLNKOBJ/ZLNKOBJ_vf157 -- 0x0047E2F0 -- tail-call thunk: ECX = this->0x6c (the sub-object at +0x6c), then `jmp 0x00614540` (RET 0x10, 4 stack arguments).
//
//   uint32_t __thiscall ZLNKOBJ_vf157(ZLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; EAX = the callee's EAX
//
//   mov ecx,[ecx+0x6c]
//   jmp 0x00614540
//   (a TAIL CALL: the callee's RET is this function's RET, its EAX is ours)
//   return callThis(0x00614540, rdp(self, 0x6c), a1, a2, a3, a4);
//
// EAX AT THE RET: 0x00614540 starts with `mov eax,fs:[0]` and sets AL (0/1) only afterwards, so its EAX (SEH chain head in bits 8..31) never depends on the caller's EAX: no entryEax needed.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf157.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf157(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    return h2::callThis<uint32_t>(0x00614540, rdp(self, 0x6c), a1, a2, a3, a4);
}

} // namespace h2::impl
