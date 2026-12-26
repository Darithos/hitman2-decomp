// FUN_005ec400 -- 0x005EC400 -- a stub "return false" for a method with two arguments: `xor al,al ; ret 8`.
//
//   uint32_t __stdcall FUN_005ec400(uint32_t a1, uint32_t a2);   // RET 8; ECX is NOT read; no direct caller: ~60 vtable data references (0x0064FFE8, 0x00659B90 ..)
//
//   xor al,al ; ret 8                                  -- only AL is written
// EAX AT THE RET: AL = 0, bits 8..31 are the caller's EAX: `entryEax` (the hook stub copies the caller's EAX into EDX), returned as (entryEax & 0xFFFFFF00).
// The argument count comes from the `ret 8` itself (identical-code folding: one body for the slot of many classes, all of whose callers push two arguments).
// Written in the `__fastcall(void* ecx, uint32_t entryEax, args...)` form (a __stdcall free function keeps the fastcall shape, lab2_task.md).
// Verified in the function lab (tests/lab/FUN_005ec400.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005ec400(void* /*ecx*/, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/) {
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
