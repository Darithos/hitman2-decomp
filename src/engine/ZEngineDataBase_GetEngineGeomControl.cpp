// ZEngineDataBase_GetEngineGeomControl -- 0x004015A0 -- return the dword at this+0x5D1B (unaligned, packed struct).
//
//   uint32_t __thiscall ZEngineDataBase_GetEngineGeomControl(ZEngineDataBase* this);   // RET; EAX = the full dword at this+0x5D1B
//
// EAX = the full dword loaded (mov eax,[ecx+0x5D1B]); no part of the caller's EAX survives.
// Verified in the function lab (tests/lab/ZEngineDataBase_GetEngineGeomControl.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_GetEngineGeomControl(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x5D1B);
}

} // namespace h2::impl
