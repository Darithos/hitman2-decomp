// ZMoveOnSpline/ZMoveOnSpline_vf173 -- 0x00592A10 -- ECX = this->0x5c, the stack argument (a float's bits) is copied onto itself, then `jmp 0x00597260` (RET 4).
//
//   uint32_t __thiscall ZMoveOnSpline_vf173(ZMoveOnSpline* this, uint32_t a1);   // RET 0x4; EAX = the callee's EAX
//
//   mov eax,[esp+4]
//   mov ecx,[ecx+0x5c]
//   mov [esp+4],eax
//   jmp 0x00597260
//   (a TAIL CALL: the callee's RET is this function's RET, its EAX is ours)
//   return callThis(0x00597260, rdp(self, 0x5c), a1);
//
// EAX AT THE RET: 0x00597260 starts with `fld [esp+4]; mov eax,[esp+4]` and writes EAX on every path: no entryEax needed. It leaves ST0 empty (FSTP) like the original.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf173.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMoveOnSpline_vf173(void* self, void* /*edx*/, uint32_t a1) {
    return h2::callThis<uint32_t>(0x00597260, rdp(self, 0x5c), a1);
}

} // namespace h2::impl
