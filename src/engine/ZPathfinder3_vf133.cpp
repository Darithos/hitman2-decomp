// ZPathfinder3 vtable slot 133 -- 0x0059C060 -- is the box (a, b) of int triples inside the bounds stored in this object.
//
//   uint32_t __thiscall ZPathfinder3_vf133(ZPathfinder3* this, uint32_t a1, uint32_t a2, const int32_t a[3], const int32_t b[3]);   // RET 0x10, EAX = 0 or 1
//
// true iff  a[i] < this->+0x10/+0x14/+0x18 (i = 0..2)  and  b[i] > this->+0x04/+0x08/+0x0C (all six signed compares), tested in that order.
// a1 and a2 are not used. Verified in the function lab (tests/lab/ZPathfinder3_vf133.cpp). Not hooked into the game.
// Returns a FULL dword (0 or 1), exactly like the original's `xor eax,eax` / `mov eax,1`: a `bool` return would leave junk in EAX bits 8..31 and callers that test
// EAX (not AL) would take the wrong branch (this crashed the pathfinder when Terminal Hospitality loaded: tools/audit_bool.py).
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPathfinder3_vf133(void* self, void* /*edx*/, uint32_t /*a1*/, uint32_t /*a2*/, const void* a, const void* b) {
    if (rd<int32_t>(a, 0x0) >= rd<int32_t>(self, 0x10)) return 0u;
    if (rd<int32_t>(a, 0x4) >= rd<int32_t>(self, 0x14)) return 0u;
    if (rd<int32_t>(a, 0x8) >= rd<int32_t>(self, 0x18)) return 0u;
    if (rd<int32_t>(b, 0x0) <= rd<int32_t>(self, 0x04)) return 0u;
    if (rd<int32_t>(b, 0x4) <= rd<int32_t>(self, 0x08)) return 0u;
    if (rd<int32_t>(b, 0x8) <= rd<int32_t>(self, 0x0C)) return 0u;
    return 1u;
}

} // namespace h2::impl
