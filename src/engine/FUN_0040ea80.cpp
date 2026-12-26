// FUN_0040ea80 -- 0x0040EA80 -- vtable stub (slots 0x0063B9F4 / 0x0063BB14): ignores its four arguments and returns false in AL only.
//
//   bool __thiscall FUN_0040ea80(void* this, uint32_t a1, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; AL = 0 (`xor al,al`), EAX bits 8..31 = the CALLER's EAX
//
// The original only writes AL: the upper 24 bits of EAX are whatever the caller had in EAX (R1 `entryEax`: the hook stub copies the caller's EAX into EDX).
// Verified in the function lab (tests/lab/FUN_0040ea80.cpp), the full EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_0040ea80(void* /*self*/, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/) {
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
