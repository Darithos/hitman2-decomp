// ZLNKOBJ/ZLNKOBJ_vf194_00519E00 -- 0x00519E00 -- tail-call thunk: `jmp 0x0045EC80` (itself `jmp 0x0047E380`), ECX untouched (plain RET, no stack arguments).
//
//   uint32_t __thiscall ZLNKOBJ_vf194_00519E00(ZLNKOBJ* this);   // RET 0x0; EAX = the callee's EAX
//
//   jmp 0x0045EC80
//   (a TAIL CALL: the callee's RET is this function's RET, its EAX is ours)
//   return callThis(0x0045EC80, self);
//
// EAX AT THE RET: 0x0045EC80 is only `jmp 0x0047E380`, whose first write is `mov eax,[esi+0x20]` before any ret: no entryEax needed.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf194_00519E00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf194_00519E00(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x0045EC80, self);
}

} // namespace h2::impl
