// ZSaveGame::SetCurOffset(unsigned) -- 0x0042B160 (virtual) -- store the offset in the buffer object that +0x0C points to, at +0x08.
//
//   void* __thiscall ZSaveGame_SetCurOffset(ZSaveGame* this, uint32_t offset);                   // RET 4; RETURNS this->0x0C (EAX = the buffer object pointer)
//
// (It was `void` until 2026-10-11: the original does MOV EAX,[ECX+0xC]; MOV ECX,[ESP+4]; MOV [EAX+8],ECX; RET 4, so EAX still holds the buffer pointer
// that was loaded from this->0x0C when it returns and a caller may read it.)
// Verified in the function lab (tests/lab/ZSaveGame_SetCurOffset.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZSaveGame_SetCurOffset(void* self, void* /*edx*/, uint32_t offset) {
    void* const buf = rdp(self, 0x0C);
    wr<uint32_t>(buf, 0x08, offset);
    return buf;
}

} // namespace h2::impl
