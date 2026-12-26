// ZActor vtable slot 364 -- 0x00467E70 -- true when the argument is 5, 6 or 7.
//
//   uint32_t __thiscall ZActor_vf364(ZActor* this, uint32_t value);              // RET 4, EAX = 0 or 1
//
// `this` is not used. Verified in the function lab (tests/lab/ZActor_vf364.cpp). Not hooked into the game.
// Returns a FULL dword (0 or 1) like the original (which ends in mov/xor/sbb/inc eax): a `bool` return leaves junk in EAX bits 8..31 and callers that test EAX would take the
// wrong branch (tools/audit_bool.py).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZActor_vf364(void* /*self*/, void* /*edx*/, uint32_t value) {
    return (value == 7 || value == 5 || value == 6) ? 1u : 0u;
}

} // namespace h2::impl
