// ZMoveOnSpline/ZMoveOnSpline_vf171 -- 0x005929C0 -- ECX = this->0x5c, the second stack argument is copied onto itself, then `jmp 0x00597390` (RET 8, 2 stack arguments).
//
//   uint32_t __thiscall ZMoveOnSpline_vf171(ZMoveOnSpline* this, uint32_t a1, uint32_t a2);   // RET 0x8; EAX = the callee's EAX
//
//   mov eax,[esp+8]
//   mov ecx,[ecx+0x5c]
//   mov [esp+8],eax
//   jmp 0x00597390
//   (a TAIL CALL: the callee's RET is this function's RET, its EAX is ours)
//   return callThis(0x00597390, rdp(self, 0x5c), a1, a2);
//
// EAX AT THE RET: 0x00597390 starts with `mov eax,[esp+4]` and writes EAX on every path: no entryEax needed.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf171.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMoveOnSpline_vf171(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    return h2::callThis<uint32_t>(0x00597390, rdp(self, 0x5c), a1, a2);
}

} // namespace h2::impl
