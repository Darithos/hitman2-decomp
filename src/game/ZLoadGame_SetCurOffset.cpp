// ZLoadGame::SetCurOffset(unsigned) -- 0x0042BA30 (virtual) -- store the offset in the buffer object that +0x0C points to, at +0x0C.
//
//   void* __thiscall ZLoadGame_SetCurOffset(ZLoadGame* this, uint32_t offset);                   // RET 4; EAX = the buffer object pointer this->0x0C (callers use it)
//
// (It was `void` until 2026-10-11: the original loads the pointer into EAX (MOV EAX,[ECX+0xC]), stores through it with ECX holding the offset, and returns with EAX
// still the pointer.)
// void* buf = this->0x0C;  buf->0x0C = offset;  return buf;
// Verified in the function lab (tests/lab/ZLoadGame_SetCurOffset.cpp), EAX compared in full. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZLoadGame_SetCurOffset(void* self, void* /*edx*/, uint32_t offset) {
    void* const buf = rdp(self, 0x0C);
    wr<uint32_t>(buf, 0x0C, offset);
    return buf;                                                             // MOV EAX,[ECX+0xC] ; MOV ECX,offset ; MOV [EAX+0xC],ECX ; RET 4
}

} // namespace h2::impl
