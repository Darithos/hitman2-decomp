// ZLoadGame::SetBufferRange(unsigned, unsigned) -- 0x0042B9B0 (virtual) -- store the two arguments at +0x14 and +0x18.
//
//   uint32_t __thiscall ZLoadGame_SetBufferRange(ZLoadGame* this, uint32_t a, uint32_t b);         // RET 8; EAX = a (callers use it)
//
// (It was `void` until 2026-10-11: the original loads `a` into EAX (MOV EAX,[ESP+4]) and returns it with the stores not touching EAX.)
// this->0x14 = a;  this->0x18 = b;  return a;
// Verified in the function lab (tests/lab/ZLoadGame_SetBufferRange.cpp), EAX compared in full. HOOKED in the played set.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLoadGame_SetBufferRange(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    wr<uint32_t>(self, 0x14, a);
    wr<uint32_t>(self, 0x18, b);
    return a;                                                               // MOV EAX,[ESP+4] ; MOV EDX,[ESP+8] ; the two stores leave EAX = a
}

} // namespace h2::impl
