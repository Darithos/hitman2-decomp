// ZSaveGame::GetCurOffset -- 0x0042B150 -- returns the dword at (*(this+0xC))+0x8.
//
//   uint32_t __thiscall ZSaveGame_GetCurOffset(ZSaveGame* this);                // RET (no stack arguments)
//
// EAX at the RET: the second loaded dword (mov eax,[ecx+0xC] ; mov eax,[eax+0x8]): ALL of EAX is written.
// Verified in the function lab (tests/lab/ZSaveGame_GetCurOffset.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZSaveGame_GetCurOffset(void* self, void* /*edx*/) {
    const void* inner = h2::rdp(self, 0xC);
    return h2::rd<uint32_t>(inner, 0x8);
}

} // namespace h2::impl
