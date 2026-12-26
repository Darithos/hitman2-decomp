// FUN_004d2860 -- 0x004D2860 -- elevator-panel helper: clear the dword at this+0x2A8 (the stack argument is not used).
//
//   uint32_t __thiscall FUN_004d2860(void* this, uint32_t unused);   // RET 4; EAX = the CALLER's EAX unchanged (the function never writes EAX)
//
//   [this+0x2A8] = 0;
//
// Convention from the asm (`mov [ecx+0x2a8],0 ; ret 4`) and the one direct caller (Command, 0x004D2304: `push eax ; mov ecx,esi ; call` and then `xor eax,eax`, so EAX is dead there).
// EAX: no instruction writes it, so the function returns the caller's EAX: `entryEax` (the hook stub passes the caller's EAX in EDX).
// Verified in the function lab (tests/lab/FUN_004d2860.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_004d2860(void* self, uint32_t entryEax, uint32_t /*unused*/) {
    h2::wr<uint32_t>(self, 0x2A8, 0u);
    return entryEax;
}

} // namespace h2::impl
