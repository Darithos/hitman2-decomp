// ZEngineDataBase_GetSceneDepth -- 0x0041D080 -- return the dword at this+0x5D0F (unaligned, packed struct).
//
//   uint32_t __thiscall ZEngineDataBase_GetSceneDepth(ZEngineDataBase* this);   // RET; EAX = the full dword at this+0x5D0F
//
// EAX = the full dword loaded (mov eax,[ecx+0x5D0F]); no part of the caller's EAX survives.
// Verified in the function lab (tests/lab/ZEngineDataBase_GetSceneDepth.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_GetSceneDepth(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x5D0F);
}

} // namespace h2::impl
