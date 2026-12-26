// FUN_00527dc0 -- 0x00527DC0 -- virtual method (vtable slot at 0x006595A8, no direct caller): fill three caller-supplied outputs with constants and return the third pointer.
//
//   uint32_t __thiscall FUN_00527dc0(void* this, float* a1, float* a2, float* a3);   // RET 0xC (3 stack arguments), ECX not read
//
//   a1[0..2] = { 0xC1900000 (-18.0f), 0x43430000 (195.0f), 0xC2900000 (-72.0f) };
//   a2[0..2] = { 0x42080000 (34.0f),  0x41700000 (15.0f),  0xC2CE0000 (-103.0f) };
//   a3[0]    = 0x42200000 (40.0f);
//   return a3;                       // EAX = the last `mov eax,[esp+0xc]` = a3, all of EAX
//
// The stack arguments are read from the caller's frame each time the original reads them (never from memory behind the pointers), so overlapping outputs behave as in the original.
// Verified in the function lab (tests/lab/FUN_00527dc0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00527dc0(void* /*self*/, void* /*edx*/, void* a1, void* a2, void* a3) {
    h2::wr<uint32_t>(a1, 0x0, 0xC1900000u);
    h2::wr<uint32_t>(a1, 0x4, 0x43430000u);
    h2::wr<uint32_t>(a1, 0x8, 0xC2900000u);
    h2::wr<uint32_t>(a2, 0x0, 0x42080000u);
    h2::wr<uint32_t>(a2, 0x4, 0x41700000u);
    h2::wr<uint32_t>(a2, 0x8, 0xC2CE0000u);
    h2::wr<uint32_t>(a3, 0x0, 0x42200000u);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(a3));
}

} // namespace h2::impl
