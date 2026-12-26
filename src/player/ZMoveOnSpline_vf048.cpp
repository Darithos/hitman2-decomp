// ZMoveOnSpline/ZMoveOnSpline_vf048 -- 0x00592A20 -- the stack argument is copied onto itself, then `jmp 0x0043D200` (RET 4 read off its own jmp target 0x005BC210), ECX untouched.
//
//   uint32_t __thiscall ZMoveOnSpline_vf048(ZMoveOnSpline* this, uint32_t a1);   // RET 0x4; EAX = the callee's EAX
//
//   mov eax,[esp+4]
//   mov [esp+4],eax
//   jmp 0x0043D200
//   (a TAIL CALL: the callee's RET is this function's RET, its EAX is ours)
//   return callThis(0x0043D200, self, a1);
//
// EAX AT THE RET: 0x0043D200 starts with `mov eax,[esp+4]` and jumps on to 0x005BC210, which rewrites EAX (`mov eax,[esi+0x3c]`) before any ret: no entryEax needed.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf048.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMoveOnSpline_vf048(void* self, void* /*edx*/, uint32_t a1) {
    return h2::callThis<uint32_t>(0x0043D200, self, a1);
}

} // namespace h2::impl
