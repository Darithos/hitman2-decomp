// ZLNKOBJ/ZLNKOBJ_vf159 -- 0x0047E310 -- tail-call thunk: ECX = this->0x6c, then `jmp 0x006144F0` (RET 4, 1 stack argument).
//
//   uint32_t __thiscall ZLNKOBJ_vf159(ZLNKOBJ* this, uint32_t a1);   // RET 0x4; EAX = the callee's EAX
//
//   mov ecx,[ecx+0x6c]
//   jmp 0x006144F0
//   (a TAIL CALL: the callee's RET is this function's RET, its EAX is ours)
//   return callThis(0x006144F0, rdp(self, 0x6c), a1);
//
// EAX AT THE RET: 0x006144F0 starts with `mov eax,[esp+4]` and ends with `xor eax,eax` / `mov eax,[..]`: full EAX written on every path, no entryEax needed.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf159.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf159(void* self, void* /*edx*/, uint32_t a1) {
    return h2::callThis<uint32_t>(0x006144F0, rdp(self, 0x6c), a1);
}

} // namespace h2::impl
