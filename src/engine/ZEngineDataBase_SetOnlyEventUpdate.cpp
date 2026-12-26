// ZEngineDataBase_SetOnlyEventUpdate -- 0x00401580 -- store the stack argument into the dword at this+0x5D2B.
//
//   uint32_t __thiscall ZEngineDataBase_SetOnlyEventUpdate(ZEngineDataBase* this, uint32_t value);   // RET 4; EAX = value
//
// EAX = the argument (mov eax,[esp+4] is left in EAX).
// Verified in the function lab (tests/lab/ZEngineDataBase_SetOnlyEventUpdate.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_SetOnlyEventUpdate(void* self, void* /*edx*/, uint32_t a0) {
    h2::wr<uint32_t>(self, 0x5D2B, a0);
    return a0;
}

} // namespace h2::impl
