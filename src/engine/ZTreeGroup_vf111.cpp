// ZTreeGroup vtable slot 111 -- 0x004556D0 -- ask `other` (vf115, flags 0x100020), then let the base class (0x0043F960) take over `other`'s state into this.
//
//   uint32_t __thiscall ZTreeGroup_vf111(ZTreeGroup* this, ZGROUP* other);                 // RET 4; EAX = the result of the 0x0043F960 call
//
// other.vf115(0x100020);                          // virtual call on the ARGUMENT (slot 0x1CC / 4 = 115), result ignored
// return callThis(0x0043F960, this, other);       // the last call: its EAX is the function's EAX (0x0043F960 copies fields and tail-jumps through a vtable slot)
// Verified in the function lab (tests/lab/ZTreeGroup_vf111.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZTreeGroup_vf111(void* self, void* /*edx*/, void* other) {
    h2::vcall<uint32_t>(other, 115, 0x100020u);
    return h2::callThis<uint32_t>(0x0043F960, self, other);
}

} // namespace h2::impl
