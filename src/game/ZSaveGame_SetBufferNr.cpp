// ZSaveGame::SetBufferNr -- 0x0042AD80 -- tail-call thunk: ForceBufferNr(this, nr + 1).
//
//   uint32_t __thiscall ZSaveGame_SetBufferNr(ZSaveGame* this, uint32_t nr);       // RET 4 (ForceBufferNr's); EAX = ForceBufferNr's EAX
//
//   mov eax,[esp+4] ; inc eax ; mov [esp+4],eax ; jmp 0x0042AD90
//   return 0x0042AD90(this, nr + 1);                                               // __thiscall, one stack argument; the increment wraps at 32 bits
//
// EAX AT THE RET: 0x0042AD90 (ForceBufferNr) begins with `mov eax,fs:[0]` (SEH prologue), so the caller's EAX never leaks; every one of its `ret 4` paths ends with the result of a call / an
// add that writes all of EAX: a plain call is exact.
// Verified in the function lab (tests/lab/ZSaveGame_SetBufferNr.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSaveGame_SetBufferNr(void* self, void* /*edx*/, uint32_t nr) {
    return h2::callThis<uint32_t>(0x0042AD90, self, nr + 1u);
}

} // namespace h2::impl
