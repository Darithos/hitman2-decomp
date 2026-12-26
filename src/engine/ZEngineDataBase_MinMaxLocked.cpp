// ZEngineDataBase::MinMaxLocked -- 0x0041CDC0 -- true when the signed dword at +0xBB3 is greater than zero (a lock count).
//
//   bool __thiscall ZEngineDataBase::MinMaxLocked(ZEngineDataBase* this);   // RET, bool in AL (upper EAX bits are the old field value)
//
// Verified in the function lab (tests/lab/ZEngineDataBase_MinMaxLocked.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZEngineDataBase_MinMaxLocked(void* self, void* /*edx*/) {
    return rd<int32_t>(self, 0xBB3) > 0;
}

} // namespace h2::impl
