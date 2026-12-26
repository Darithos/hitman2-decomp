// FUN_00410200 -- 0x00410200 -- a virtual method that returns true and ignores everything: `mov al,1 ; ret 8`.
//
//   uint32_t __thiscall FUN_00410200(void* this /*unused*/, uint32_t a1, uint32_t a2);     // RET 8: two stack arguments (never read); ECX not read; vtable slot 63 of the class at 0x0063BA40 (data ref 0x0063BB3C)
//
//   al = 1;                                                          // `mov al,1` writes ONLY AL
//   return (entryEax & 0xFFFFFF00) | 1;                              // EAX bits 8..31 are the CALLER's EAX at the call: `entryEax` (the hook stub copies the caller's EAX into EDX)
//
// Verified in the function lab (tests/lab/FUN_00410200.cpp; EaxThunk with a random entry EAX, full 32 bits compared). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_00410200(void* /*ecx*/, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/) {
    return (entryEax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
