// FUN_0048a970 -- 0x0048A970 -- set bit 0 of the flag dword at this+0x84 (19 callers, all `call` with ECX = the object).
//
//   uint32_t __thiscall FUN_0048a970(void* this);      // plain RET, no stack argument; EAX is never written: returns the CALLER's EAX
//
//   [this+0x84] |= 1 ; ret          (`or dword ptr [ecx+0x84],1`, one read-modify-write)
// EAX (R1): never written -> `entryEax` (the hook stub copies the caller's EAX into EDX for a second parameter named entryEax).
// Verified in the function lab (tests/lab/FUN_0048a970.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0048a970(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x84, h2::rd<uint32_t>(self, 0x84) | 1u);
    return entryEax;
}

} // namespace h2::impl
