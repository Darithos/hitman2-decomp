// ZAllocMany vtable slot 194 -- 0x00422750 -- this->+0x08 = (andMask & this->+0x08) | orBits.
//
//   uint32_t __thiscall ZAllocMany_vf194(ZAllocMany* this, uint32_t orBits, uint32_t andMask);   // RET 8 (orBits is the first argument); RETURNS the new value
//
// The original leaves the value it just stored (EAX = (andMask & old) | orBits) in EAX and callers use it (21 call sites read EAX).
// Verified in the function lab (tests/lab/ZAllocMany_vf194.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZAllocMany_vf194(void* self, void* /*edx*/, uint32_t orBits, uint32_t andMask) {
    const uint32_t v = (andMask & rd<uint32_t>(self, 0x08)) | orBits;
    wr<uint32_t>(self, 0x08, v);
    return v;
}

} // namespace h2::impl
