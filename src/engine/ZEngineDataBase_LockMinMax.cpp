// ZEngineDataBase_LockMinMax -- 0x0041CDA0 -- increment the dword at this+0xBB3 (unaligned); flags only, EAX untouched.
//
//   uint32_t __thiscall ZEngineDataBase_LockMinMax(ZEngineDataBase* this);   // RET; EAX is never written
//
// EAX is never written: returns the CALLER's EAX on entry (`entryEax`).
// Verified in the function lab (tests/lab/ZEngineDataBase_LockMinMax.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_LockMinMax(void* self, uint32_t entryEax) {
    h2::wr<uint32_t>(self, 0xBB3, h2::rd<uint32_t>(self, 0xBB3) + 1u);
    return entryEax;
}

} // namespace h2::impl
