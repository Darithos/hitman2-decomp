// ZEngineDataBase::ResourcesDisabled -- 0x004246B0 -- true when the dword at +0x5D23 is non-zero.
//
//   bool __thiscall ZEngineDataBase::ResourcesDisabled(ZEngineDataBase* this);   // RET, bool in AL (upper EAX bits are the old field value)
//
// Verified in the function lab (tests/lab/ZEngineDataBase_ResourcesDisabled.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZEngineDataBase_ResourcesDisabled(void* self, void* /*edx*/) {
    return rd<uint32_t>(self, 0x5D23) != 0;
}

} // namespace h2::impl
