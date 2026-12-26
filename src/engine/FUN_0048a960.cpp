// FUN_0048a960 -- 0x0048A960 -- clear bit 0 of the flag dword at this+0x84 (13 callers, all `call` with ECX = the object).
//
//   uint32_t __thiscall FUN_0048a960(void* this);      // plain RET, no stack argument; EAX is never written: returns the CALLER's EAX
//
//   [this+0x84] &= 0xFFFFFFFE ; ret          (`and dword ptr [ecx+0x84],0xFFFFFFFE`, one read-modify-write)
// EAX (R1): never written -> `entryEax` (the hook stub copies the caller's EAX into EDX for a second parameter named entryEax).
// Verified in the function lab (tests/lab/FUN_0048a960.cpp), full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0048a960(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0x84, h2::rd<uint32_t>(self, 0x84) & 0xFFFFFFFEu);
    return entryEax;
}

} // namespace h2::impl
