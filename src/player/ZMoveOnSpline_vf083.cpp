// ZMoveOnSpline/ZMoveOnSpline_vf083 -- 0x005954F0 -- tail-call thunk: `jmp 0x00592780`, ECX untouched (plain RET, no stack arguments).
//
//   uint32_t __thiscall ZMoveOnSpline_vf083(ZMoveOnSpline* this);   // RET 0x0; EAX = the callee's EAX
//
//   jmp 0x00592780
//   (a TAIL CALL: the callee's RET is this function's RET, its EAX is ours)
//   return callThis(0x00592780, self);
//
// EAX AT THE RET: 0x00592780 calls 0x0043E670 and then `mov eax,[esi]` / (via 0x005927A0) `mov eax,[0x6A8C64]` before any ret: full EAX written, no entryEax needed.
// Verified in the function lab (tests/lab/ZMoveOnSpline_vf083.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZMoveOnSpline_vf083(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00592780, self);
}

} // namespace h2::impl
