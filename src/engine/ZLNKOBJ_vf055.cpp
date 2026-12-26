// ZLNKOBJ/ZLNKOBJ_vf055 -- 0x00484A40 -- tail-call thunk: `jmp 0x0047CB20` with ECX and the stack untouched (RET 0x10, 4 stack arguments).
//
//   uint32_t __thiscall ZLNKOBJ_vf055(ZLNKOBJ* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; EAX = the callee's EAX
//
//   jmp 0x0047CB20
//   (a TAIL CALL: the callee's RET is this function's RET, its EAX is ours)
//   return callThis(0x0047CB20, self, a1, a2, a3, a4);
//
// EAX AT THE RET: 0x0047CB20 starts with `mov eax,[esi+8]` before any ret: full EAX is written on every path, no entryEax needed.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf055.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf055(void* self, void* /*edx*/, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4) {
    return h2::callThis<uint32_t>(0x0047CB20, self, a1, a2, a3, a4);
}

} // namespace h2::impl
