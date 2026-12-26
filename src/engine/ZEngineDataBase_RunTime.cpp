// ZEngineDataBase::RunTime -- 0x0041FD20 -- mov al,[ecx+0xBAC]; ret: defines only AL, EAX bits 8..31 are the CALLER's EAX on entry (hence `entryEax`).
//
//   uint32_t __thiscall RunTime(ZEngineDataBase* this);   // RET; returns the byte this+0xBAC in AL only
//
// EAX = (entry EAX & 0xFFFFFF00) | byte[this+0xBAC].  Hook stub: the second parameter is named `entryEax`, so the stub passes the caller's EAX in EDX.
// Verified in the function lab (tests/lab/ZEngineDataBase_RunTime.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_RunTime(void* self, uint32_t entryEax) {
    return (entryEax & 0xFFFFFF00u) | rd<uint8_t>(self, 0xBAC);
}

} // namespace h2::impl
