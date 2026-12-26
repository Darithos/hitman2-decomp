// ZGEOM vtable slot 17 -- 0x0043BD70 -- allocate this->0x10 (a zeroed 0x20-byte block with vtable 0x006414F8) when it is null.
//
//   uint32_t __thiscall ZGEOM_vf017(ZGEOM* this);                                     // plain RET; EAX = this->0x10 (existing, or the new block) / 0 when the allocation failed
//
// if (this->0x10 != 0) return this->0x10;
// p = 0x004DFA10(0x20);                                         (__cdecl allocator, the caller pops the argument)
// if (p == 0) { this->0x10 = 0; return 0; }
// p[1..7] = 0;  p[0] = 0x006414F8;  this->0x10 = p;  return p;
//
// Verified in the function lab (tests/lab/ZGEOM_vf017.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGEOM_vf017(void* self, void* /*edx*/) {
    const uint32_t cur = rd<uint32_t>(self, 0x10);
    if (cur != 0) return cur;
    void* const p = h2::callCdecl<void*>(0x004DFA10, 0x20u);
    if (p == nullptr) {
        wr<uint32_t>(self, 0x10, 0u);
        return 0u;
    }
    wr<uint32_t>(p, 0x04, 0u);
    wr<uint32_t>(p, 0x08, 0u);
    wr<uint32_t>(p, 0x0C, 0u);
    wr<uint32_t>(p, 0x10, 0u);
    wr<uint32_t>(p, 0x14, 0u);
    wr<uint32_t>(p, 0x18, 0u);
    wr<uint32_t>(p, 0x1C, 0u);
    wr<uint32_t>(p, 0x00, 0x006414F8u);
    const uint32_t pv = static_cast<uint32_t>(reinterpret_cast<uintptr_t>(p));
    wr<uint32_t>(self, 0x10, pv);
    return pv;
}

} // namespace h2::impl
