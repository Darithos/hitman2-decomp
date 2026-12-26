// ZEngineDataBase::ForceExtraGeom -- 0x005FA140 -- mov al,1; ret: defines only AL, EAX bits 8..31 are the CALLER's EAX on entry (hence `entryEax`).
//
//   uint32_t __thiscall ForceExtraGeom(ZEngineDataBase* this);   // RET; AL = 1 only
//
// EAX = (entry EAX & 0xFFFFFF00) | 1.  Hook stub: the second parameter is named `entryEax`, so the stub passes the caller's EAX in EDX.
// Verified in the function lab (tests/lab/ZEngineDataBase_ForceExtraGeom.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_ForceExtraGeom(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
