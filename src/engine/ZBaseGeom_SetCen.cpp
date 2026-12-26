// ZBaseGeom::SetCen -- 0x005BBCE0 -- set the centre (three raw float bit patterns) and mark the geom's bounds dirty.
//
//   uint32_t __thiscall ZBaseGeom::SetCen(ZBaseGeom* this, uint32_t x, uint32_t y, uint32_t z);   // RET 0x0C; EAX = z (`mov eax,[esp+0xC]`, all of EAX)
//
//   this[0x30] = x;  this[0x38] = z;  this[0x34] = y;      // raw dword moves (floats are not touched by the FPU), stored in this order
//   this[0x3C] |= 0x100000;                                // read-modify-write of the flags dword
//   return z;
//
// Verified as a thiscall with three stack arguments in the callers (0x00454D25: `push 0; push 0; push 0; mov ecx,[esi+8]; call`). The sibling at 0x005BBD00 takes a pointer instead.
// Verified in the function lab (tests/lab/ZBaseGeom_SetCen.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZBaseGeom_SetCen(void* self, void* /*edx*/, uint32_t x, uint32_t y, uint32_t z) {
    h2::wr<uint32_t>(self, 0x30, x);
    h2::wr<uint32_t>(self, 0x38, z);
    h2::wr<uint32_t>(self, 0x34, y);
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(self, 0x3C) | 0x00100000u);
    return z;
}

} // namespace h2::impl
