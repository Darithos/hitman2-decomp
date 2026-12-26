// ZOctree::SetOrigin -- 0x005C9130 -- copy the origin triple (three raw dwords) from a vector into this+4.
//
//   uint32_t __thiscall ZOctree::SetOrigin(ZOctree* this, const void* v);   // RET 4; EAX = v[2] (the last dword loaded: `mov eax,[eax+8]`, all of EAX)
//
//   this[0x04] = v[0]; this[0x08] = v[1]; this[0x0C] = v[2];   // raw dword moves, load/store alternately (a vector overlapping the object behaves as in the original)
//   return v[2];
//
// Callers: 0x0045676A (`push v; mov ecx,tree; call`) and a TAIL `jmp 0x005C9130` at 0x005C8D94 (a function that returns this one's EAX: so EAX = v[2] is read).
// Verified in the function lab (tests/lab/ZOctree_SetOrigin.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZOctree_SetOrigin(void* self, void* /*edx*/, const void* v) {
    h2::wr<uint32_t>(self, 0x4, h2::rd<uint32_t>(v, 0x0));
    h2::wr<uint32_t>(self, 0x8, h2::rd<uint32_t>(v, 0x4));
    const uint32_t z = h2::rd<uint32_t>(v, 0x8);
    h2::wr<uint32_t>(self, 0xC, z);
    return z;
}

} // namespace h2::impl
