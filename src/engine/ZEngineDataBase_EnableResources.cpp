// ZEngineDataBase::EnableResources() -- 0x00424680 -- decrement the "resources disabled" counter at +0x5D23 if it is not zero.
//
//   uint32_t __thiscall ZEngineDataBase_EnableResources(ZEngineDataBase* this);   // RET; EAX = the counter after the call (0 when it was already 0), callers use it
//
// n = this->+0x5D23;  if (n != 0) { --n; this->+0x5D23 = n; }  return n;     // MOV EAX,[ECX+0x5D23] ... DEC EAX ... MOV [ECX+0x5D23],EAX ... RET
// (It was `void` until 2026-10-11: the original leaves the (new) counter value in EAX on both paths.)
// Verified in the function lab (tests/lab/ZEngineDataBase_EnableResources.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZEngineDataBase_EnableResources(void* self, void* /*edx*/) {
    uint32_t n = rd<uint32_t>(self, 0x5D23);
    if (n != 0) {
        --n;
        wr<uint32_t>(self, 0x5D23, n);
    }
    return n;
}

} // namespace h2::impl
