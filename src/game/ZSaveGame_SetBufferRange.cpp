// ZSaveGame::SetBufferRange(unsigned, unsigned) -- 0x0042AD60 (virtual) -- store the two arguments at +0x10 and +0x14.
//
//   uint32_t __thiscall ZSaveGame_SetBufferRange(ZSaveGame* this, uint32_t a, uint32_t b);         // RET 8; RETURNS a (EAX = the first argument)
//
// (It was `void` until 2026-10-11: the original does MOV EAX,[ESP+4] ... MOV [ECX+0x10],EAX ... RET 8, so EAX still holds `a` when it returns and a caller
// may read it. EDX is loaded with b and stored, EAX is not touched again.)
// Verified in the function lab (tests/lab/ZSaveGame_SetBufferRange.cpp). HOOKED in the played set.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSaveGame_SetBufferRange(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    wr<uint32_t>(self, 0x10, a);
    wr<uint32_t>(self, 0x14, b);
    return a;
}

} // namespace h2::impl
