// ZEngineDataBase::CheckGRefActive -- 0x00424340 -- is this geom reference active: forward to the object at this->0x4.
//
//   uint32_t __thiscall ZEngineDataBase_CheckGRefActive(ZEngineDataBase* this, uint32_t ref);  // RET 4 (the jump target's); EAX = the callee's EAX (full dword, NOT a bool)
//
//   mov ecx,[ecx+4] ; jmp 0x00428490            (a TAIL CALL: the callee's RET 4 is this function's RET, its EAX is ours)
//   return callThis(0x00428490, this->0x4, ref);
//
// The callee (0x00428490) loads EAX = its own stack argument first; two paths then only write AL (`xor al,al` / `mov al,1`), so bits 8..31 of its EAX are those of `ref` (that is the callee's
// own behaviour, it runs for real in the game and never depends on the caller's EAX). The last path ends in `jmp [edx+0x14]` of the object at ecx->0x8. So no entryEax is needed.
// Verified in the function lab (tests/lab/ZEngineDataBase_CheckGRefActive.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_CheckGRefActive(void* self, void* /*edx*/, uint32_t ref) {
    return h2::callThis<uint32_t>(0x00428490, rdp(self, 0x4), ref);
}

} // namespace h2::impl
