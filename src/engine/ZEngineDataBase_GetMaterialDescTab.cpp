// ZEngineDataBase::GetMaterialDescTab -- 0x00422C60 -- lea eax,[ecx+0xAEC]; ret: address of an embedded table at this+0xAEC (no memory access, the 32-bit sum wraps).
//
//   REFTAB* __thiscall GetMaterialDescTab(ZEngineDataBase* this);   // RET; returns this+0xAEC
//
// EAX = this + 0xAEC (full 32-bit, wraps).
// Verified in the function lab (tests/lab/ZEngineDataBase_GetMaterialDescTab.cpp, full EAX and the RET n stack pop compared). Not hooked into the game.
#include <cstdint>
#include <cstring>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZEngineDataBase_GetMaterialDescTab(void* self, void* /*edx*/) {
    return static_cast<uint8_t*>(self) + 0xAEC;
}

} // namespace h2::impl
