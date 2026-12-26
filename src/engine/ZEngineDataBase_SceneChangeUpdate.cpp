// ZEngineDataBase_SceneChangeUpdate -- 0x004015B0 -- return the byte at this+0xBA9 in AL.
//
//   uint32_t __thiscall ZEngineDataBase_SceneChangeUpdate(ZEngineDataBase* this);   // RET; only AL is written (mov al,[ecx+0xBA9])
//
// EAX bits 8..31 are the CALLER's EAX on entry (`entryEax`), AL = the byte at this+0xBA9.
// Verified in the function lab (tests/lab/ZEngineDataBase_SceneChangeUpdate.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_SceneChangeUpdate(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | h2::rd<uint8_t>(self, 0xBA9);
}

} // namespace h2::impl
