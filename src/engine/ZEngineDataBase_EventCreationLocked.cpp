// ZEngineDataBase_EventCreationLocked -- 0x0041CDF0 -- return the byte at this+0xBAD in AL.
//
//   uint32_t __thiscall ZEngineDataBase_EventCreationLocked(ZEngineDataBase* this);   // RET; only AL is written (mov al,[ecx+0xBAD])
//
// EAX bits 8..31 are the CALLER's EAX on entry (`entryEax`), AL = the byte at this+0xBAD.
// Verified in the function lab (tests/lab/ZEngineDataBase_EventCreationLocked.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_EventCreationLocked(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 0xBAD);
}

} // namespace h2::impl
