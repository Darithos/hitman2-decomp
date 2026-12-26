// ZEngineDataBase::DisableResources -- 0x004246A0 -- ++ the UNALIGNED dword this->0x5D23 (inc dword ptr, wraps 0xFFFFFFFF -> 0). EAX is never written: it is the CALLER's EAX on entry.
//
//   uint32_t __thiscall DisableResources(ZEngineDataBase* this);   // RET; EAX = caller's EAX
//
// EAX = entry EAX (never written).  Hook stub: the second parameter is named `entryEax`, so the stub passes the caller's EAX in EDX.
// Verified in the function lab (tests/lab/ZEngineDataBase_DisableResources.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_DisableResources(void* self, uint32_t entryEax) {
    wr<uint32_t>(self, 0x5D23, rd<uint32_t>(self, 0x5D23) + 1u);
    return entryEax;
}

} // namespace h2::impl
