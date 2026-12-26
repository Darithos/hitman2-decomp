// ZLNKOBJ/ZLNKOBJ_vf158 -- 0x0047E300 -- tail-call thunk: ECX = this->0x6c, then `jmp 0x006146A0` (RET 8, 2 stack arguments).
//
//   uint32_t __thiscall ZLNKOBJ_vf158(ZLNKOBJ* this, uint32_t a1, uint32_t a2);   // RET 0x8; EAX = the callee's EAX
//
//   mov ecx,[ecx+0x6c]
//   jmp 0x006146A0
//   (a TAIL CALL: the callee's RET is this function's RET, its EAX is ours)
//   return callThis(0x006146A0, rdp(self, 0x6c), a1, a2);
//
// EAX AT THE RET: 0x006146A0 writes EAX (`mov eax,fs:[0]`) before any path returns: no entryEax needed.
// Verified in the function lab (tests/lab/ZLNKOBJ_vf158.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf158(void* self, void* /*edx*/, uint32_t a1, uint32_t a2) {
    return h2::callThis<uint32_t>(0x006146A0, rdp(self, 0x6c), a1, a2);
}

} // namespace h2::impl
