// FUN_005f8320 -- 0x005F8320 -- constant "true" method with six arguments: return AL = 1.
//
//   uint32_t __thiscall FUN_005f8320(void* this, a1..a6);           // RET 0x18 (six stack arguments, all unused); `mov al,1` writes only AL
//
//   return (entryEax & 0xFFFFFF00) | 1 ;
// EAX AT THE RET: only AL is written, so EAX = (the caller's EAX & 0xFFFFFF00) | 1: `entryEax` (the hook stub passes the caller's EAX in EDX).
// No direct caller: referenced only from the vtable cells 0x00661FE0 and 0x00661FF8, so the convention is by slot: ECX is never read; RET 0x18 pops six stack arguments, reproduced here by
// six dummy parameters under __fastcall (ECX = this is a dummy, EDX carries entryEax).
// Verified in the function lab (tests/lab/FUN_005f8320.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005f8320(void* /*ecx*/, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/, uint32_t /*a4*/, uint32_t /*a5*/, uint32_t /*a6*/) {
    return (entryEax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
