// ZLoadGame_GetCurOffset -- 0x0042BA40 -- ZLoadGame::GetCurOffset: return *(uint32_t*)(*(uint32_t*)(this+0xC) + 0xC).
//
//   uint32_t __thiscall ZLoadGame_GetCurOffset(ZLoadGame* this);                  // RET; EAX = dword at (this->0xC)+0xC (the inner object is dereferenced, never null-checked)
//
// EAX at the RET: mov eax,[ecx+0xC] ; mov eax,[eax+0xC] ; ret -> the loaded dword, all 32 bits.
// Verified in the function lab (tests/lab/ZLoadGame_GetCurOffset.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLoadGame_GetCurOffset(void* self, void* /*edx*/) {
    const void* inner = rdp(self, 0xC);
    return rd<uint32_t>(inner, 0xC);
}

} // namespace h2::impl
