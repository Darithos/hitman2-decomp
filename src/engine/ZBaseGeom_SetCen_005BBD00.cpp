// ZBaseGeom::SetCen (pointer overload) -- 0x005BBD00 -- copy the centre triple from a vector and mark the geom's bounds dirty.
//
//   uint32_t __thiscall ZBaseGeom::SetCen(ZBaseGeom* this, const void* v);   // RET 4; EAX = v[2] (the last dword loaded: `mov eax,[eax+8]`, all of EAX)
//
//   this[0x30] = v[0]; this[0x34] = v[1]; this[0x38] = v[2];   // raw dword moves, load/store alternately (a vector overlapping the object behaves as in the original)
//   this[0x3C] |= 0x100000;
//   return v[2];
//
// Verified as a thiscall in the callers (0x00438B3A: `lea eax,[esi+0x24]; push eax; mov ecx,[esi+8]; call`). The sibling at 0x005BBCE0 takes three values.
// Verified in the function lab (tests/lab/ZBaseGeom_SetCen_005BBD00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZBaseGeom_SetCen_005BBD00(void* self, void* /*edx*/, const void* v) {
    h2::wr<uint32_t>(self, 0x30, h2::rd<uint32_t>(v, 0x0));
    h2::wr<uint32_t>(self, 0x34, h2::rd<uint32_t>(v, 0x4));
    const uint32_t z = h2::rd<uint32_t>(v, 0x8);
    h2::wr<uint32_t>(self, 0x38, z);
    h2::wr<uint32_t>(self, 0x3C, h2::rd<uint32_t>(self, 0x3C) | 0x00100000u);
    return z;
}

} // namespace h2::impl
