// ZEngineDataBase::GetSceneCom -- 0x00422270 -- lea eax,[ecx+0x1C4B]; ret: address of an embedded object at this+0x1C4B (no memory access, the 32-bit sum wraps).
//
//   CCom* __thiscall GetSceneCom(ZEngineDataBase* this);   // RET; returns this+0x1C4B
//
// EAX = this + 0x1C4B (full 32-bit, wraps).
// Verified in the function lab (tests/lab/ZEngineDataBase_GetSceneCom.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZEngineDataBase_GetSceneCom(void* self, void* /*edx*/) {
    return static_cast<uint8_t*>(self) + 0x1C4B;
}

} // namespace h2::impl
