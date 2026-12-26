// ZHITMAN2 vtable slot 389 -- 0x0051A900 -- true when the object pointer at +0x1256 is non-null and the dword at its +0x450 is non-zero.
//
//   uint32_t __thiscall ZHITMAN2_vf389(ZHITMAN2* this);                          // RET, EAX = 0 or 1
//
// Verified in the function lab (tests/lab/ZHITMAN2_vf389.cpp). Not hooked into the game.
// Returns a FULL dword (0 or 1) like the original (which ends in mov/xor/sbb/inc eax): a `bool` return leaves junk in EAX bits 8..31 and callers that test EAX would take the
// wrong branch (tools/audit_bool.py).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZHITMAN2_vf389(void* self, void* /*edx*/) {
    void* p = rdp(self, 0x1256);
    return (p != nullptr && rd<uint32_t>(p, 0x450) != 0) ? 1u : 0u;
}

} // namespace h2::impl
