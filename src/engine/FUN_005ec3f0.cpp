// FUN_005ec3f0 -- 0x005EC3F0 -- a stub "return false" for a method with one argument: `xor al,al ; ret 4`.
//
//   uint32_t __stdcall FUN_005ec3f0(uint32_t a1);      // RET 4; ECX is NOT read (a __thiscall method whose body ignores `this`); no direct caller: ~190 vtable data references (0x0063C034, 0x0064FFCC ..)
//
//   xor al,al ; ret 4                                  -- only AL is written
// EAX AT THE RET: AL = 0, bits 8..31 are the caller's EAX: `entryEax` (the hook stub copies the caller's EAX into EDX), returned as (entryEax & 0xFFFFFF00).
// The argument count comes from the `ret 4` itself (identical-code folding makes this one body the slot of many classes, all of whose callers push one argument).
// Written in the `__fastcall(void* ecx, uint32_t entryEax, args...)` form (a __stdcall free function keeps the fastcall shape, lab2_task.md).
// Verified in the function lab (tests/lab/FUN_005ec3f0.cpp; EaxThunk). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall FUN_005ec3f0(void* /*ecx*/, uint32_t entryEax, uint32_t /*a1*/) {
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
