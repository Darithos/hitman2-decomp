// ZCAMERA vtable slot 143 -- 0x00434820 -- true when bit 5 (0x20) of the dword at +0x44 is set.
//
//   uint32_t __thiscall ZCAMERA_vf143(ZCAMERA* this);                            // RET, EAX = 0 or 1 (the whole of EAX is written)
//
// Verified in the function lab (tests/lab/ZCAMERA_vf143.cpp). Not hooked into the game.
// Returns a FULL dword (0 or 1) like the original (which ends in mov/xor/sbb/inc eax): a `bool` return leaves junk in EAX bits 8..31 and callers that test EAX would take the
// wrong branch (tools/audit_bool.py).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCAMERA_vf143(void* self, void* /*edx*/) {
    return (rd<uint32_t>(self, 0x44) & 0x20u) != 0 ? 1u : 0u;
}

} // namespace h2::impl
