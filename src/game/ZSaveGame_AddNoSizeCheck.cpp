// ZSaveGame::AddNoSizeCheck -- 0x0042AE50 -- tail-call thunk: call 0x0042AAD0 (the internal buffer Add) on the object at this+0xC with the same two arguments.
//
//   uint32_t __thiscall ZSaveGame_AddNoSizeCheck(ZSaveGame* this, void* data, uint32_t size);      // RET 8 (the jump target's); EAX = the callee's EAX
//
//   mov ecx,[ecx+0xc] ; jmp 0x0042AAD0
//   return 0x0042AAD0(*(void**)(this+0xC), data, size);                                             // __thiscall, two stack arguments
//
// EAX AT THE RET: 0x0042AAD0 has a single `ret 8`, reached after `mov eax,edx` (the new write position), so it always writes all of EAX: the caller's EAX never leaks, a plain call is exact.
// Verified in the function lab (tests/lab/ZSaveGame_AddNoSizeCheck.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSaveGame_AddNoSizeCheck(void* self, void* /*edx*/, void* data, uint32_t size) {
    return h2::callThis<uint32_t>(0x0042AAD0, rdp(self, 0xC), data, size);
}

} // namespace h2::impl
