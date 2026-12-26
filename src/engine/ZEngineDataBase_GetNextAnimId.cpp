// ZEngineDataBase::GetNextAnimId -- 0x00424350 -- post-increment of the animation id counter at +0x5D27; returns the value before the increment.
//
//   uint32_t __thiscall ZEngineDataBase::GetNextAnimId(ZEngineDataBase* this);   // RET
//
// Verified in the function lab (tests/lab/ZEngineDataBase_GetNextAnimId.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_GetNextAnimId(void* self, void* /*edx*/) {
    const uint32_t id = rd<uint32_t>(self, 0x5D27);
    wr<uint32_t>(self, 0x5D27, id + 1);
    return id;
}

} // namespace h2::impl
