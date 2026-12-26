// ZEngineDataBase_UnlockEventCreation -- 0x0041CDE0 -- store the byte 0 at this+0xBAD.
//
//   uint32_t __thiscall ZEngineDataBase_UnlockEventCreation(ZEngineDataBase* this);   // RET; EAX is never written
//
// EAX is never written: returns the CALLER's EAX on entry (`entryEax`).
// Verified in the function lab (tests/lab/ZEngineDataBase_UnlockEventCreation.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_UnlockEventCreation(void* self, uint32_t entryEax) {
    h2::wr<uint8_t>(self, 0xBAD, (uint8_t)0);
    return entryEax;
}

} // namespace h2::impl
