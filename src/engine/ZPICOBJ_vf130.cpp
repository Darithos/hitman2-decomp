// ZPICOBJ vtable slot 130 -- 0x0044B5A0 -- copy a 3-dword record (a vector) into this->+0x18, +0x1C, +0x20.
//
//   uint32_t __thiscall ZPICOBJ_vf130(ZPICOBJ* this, const uint32_t src[3]);     // RET 4; RETURNS src[2] (EAX = the last dword read, callers may use it)
//
// Read, write, read, write, ... in that order. The original's last instruction pair is `MOV EAX,[EAX+8]; MOV [ECX+0x20],EAX`, so EAX holds the
// value read from src+8 (before the store: src may overlap this+0x20). Verified in the function lab (tests/lab/ZPICOBJ_vf130.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPICOBJ_vf130(void* self, void* /*edx*/, const void* src) {
    wr<uint32_t>(self, 0x18, rd<uint32_t>(src, 0x0));
    wr<uint32_t>(self, 0x1C, rd<uint32_t>(src, 0x4));
    const uint32_t last = rd<uint32_t>(src, 0x8);
    wr<uint32_t>(self, 0x20, last);
    return last;
}

} // namespace h2::impl
