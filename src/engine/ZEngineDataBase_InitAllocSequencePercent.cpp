// ZEngineDataBase::InitAllocSequencePercent -- 0x00422CD0 -- this->0xBAF (an UNALIGNED dword) = 0. The two stack arguments are popped (RET 8) and never read. EAX is never written: it is the CALLER's EAX on entry.
//
//   uint32_t __thiscall InitAllocSequencePercent(ZEngineDataBase* this, CHUNKFILE* param_1, uint32_t param_2);   // RET 8; EAX = caller's EAX
//
// EAX = entry EAX (never written).  Hook stub: the second parameter is named `entryEax`, so the stub passes the caller's EAX in EDX.
// Verified in the function lab (tests/lab/ZEngineDataBase_InitAllocSequencePercent.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_InitAllocSequencePercent(void* self, uint32_t entryEax, void* /*chunkFile*/, uint32_t /*flag*/) {
    wr<uint32_t>(self, 0xBAF, 0u);
    return entryEax;
}

} // namespace h2::impl
