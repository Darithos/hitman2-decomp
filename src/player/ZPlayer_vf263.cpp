// ZPlayer vtable slot 263 -- 0x0045B840 -- true when any of the flag bits 0x6160 is set in the dword at +0x440 and bit 0x10000 is clear.
//
//   uint32_t __thiscall ZPlayer_vf263(ZPlayer* this);                            // RET, EAX = 0 or 1
//
// Verified in the function lab (tests/lab/ZPlayer_vf263.cpp). Not hooked into the game.
// Returns a FULL dword (0 or 1) like the original (which ends in mov/xor/sbb/inc eax): a `bool` return leaves junk in EAX bits 8..31 and callers that test EAX would take the
// wrong branch (tools/audit_bool.py).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPlayer_vf263(void* self, void* /*edx*/) {
    const uint32_t flags = rd<uint32_t>(self, 0x440);
    return ((flags & 0x6160) != 0 && (flags & 0x10000) == 0) ? 1u : 0u;
}

} // namespace h2::impl
