// FUN_005ec3b0 -- 0x005EC3B0 -- return a1->+0x0C, or 0 for a null a1.
//
//   uint32_t __stdcall FUN_005ec3b0(void* a1);          // RET 4; ECX is NOT read (a __thiscall method whose body ignores `this`); vtable data references only (0x00661524, 0x00661914)
//
//   eax = a1 ; if (eax == 0) return 0 ;                 // `test eax,eax ; jnz` : the null path returns with EAX = 0 (= a1)
//   return [a1 + 0x0C] ;
// EAX AT THE RET: written in full on both paths (a1 == 0 -> EAX is the zero just tested; else `mov eax,[eax+0xC]`), so no entryEax.
// Written in the `__fastcall(void* ecx, void* edx, args...)` form (a __stdcall free function keeps the fastcall shape, lab2_task.md).
// Verified in the function lab (tests/lab/FUN_005ec3b0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_005ec3b0(void* /*ecx*/, void* /*edx*/, void* a1) {
    if (a1 == nullptr) return 0u;
    return h2::rd<uint32_t>(a1, 0x0C);
}

} // namespace h2::impl
