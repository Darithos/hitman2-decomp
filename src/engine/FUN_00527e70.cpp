// FUN_00527e70 -- 0x00527E70 -- a vtable-only method (referenced from the vtable data at 0x006595E8): fill three output buffers with constants (two float triples and one float).
//
//   uint32_t __stdcall FUN_00527e70(float* a, float* b, float* c);     // RET 0xC, ECX/EDX never read (so a stdcall/thiscall-with-unused-this: __fastcall(ecx, edx, a, b, c)); EAX = c (all of EAX)
//
//   a[0] = -38.0f (0xC2180000); a[1] = 120.0f (0x42F00000); a[2] = -72.0f (0xC2900000);
//   b[0] =  34.0f (0x42080000); b[1] = 80.0f  (0x42A00000); b[2] = -103.0f (0xC2CE0000);
//   c[0] =  40.0f (0x42200000);
//   return c;                                   // `mov eax,[esp+0xc]` is the last EAX write
//
// The stores keep the original's order (the buffers may overlap: the later store wins). Only vtable-slot caller (0x006595E8).
// Verified in the function lab (tests/lab/FUN_00527e70.cpp), overlapping pointers included. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00527e70(void* /*ecx*/, void* /*edx*/, void* a, void* b, void* c) {
    h2::wr<uint32_t>(a, 0, 0xC2180000u);
    h2::wr<uint32_t>(a, 4, 0x42F00000u);
    h2::wr<uint32_t>(a, 8, 0xC2900000u);
    h2::wr<uint32_t>(b, 0, 0x42080000u);
    h2::wr<uint32_t>(b, 4, 0x42A00000u);
    h2::wr<uint32_t>(b, 8, 0xC2CE0000u);
    h2::wr<uint32_t>(c, 0, 0x42200000u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(c));
}

} // namespace h2::impl
