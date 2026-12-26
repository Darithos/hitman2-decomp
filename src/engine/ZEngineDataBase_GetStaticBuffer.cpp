// ZEngineDataBase_GetStaticBuffer -- 0x0041C1B0 -- return the dword at this+0x1C47 (unaligned, packed struct).
//
//   uint32_t __thiscall ZEngineDataBase_GetStaticBuffer(ZEngineDataBase* this);   // RET; EAX = the full dword at this+0x1C47
//
// EAX = the full dword loaded (mov eax,[ecx+0x1C47]); no part of the caller's EAX survives.
// Verified in the function lab (tests/lab/ZEngineDataBase_GetStaticBuffer.cpp), full 32-bit EAX and the written memory compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZEngineDataBase_GetStaticBuffer(void* self, void* /*edx*/) {
    return h2::rd<uint32_t>(self, 0x1C47);
}

} // namespace h2::impl
