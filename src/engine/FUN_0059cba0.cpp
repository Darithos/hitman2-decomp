// FUN_0059cba0 -- 0x0059CBA0 -- constructor of a box-like object (vtable 0x0065E8D8): copy a 3-dword vector, clear three fields, set 1e6f and a tag (timeslicing.h).
//
//   void* __thiscall FUN_0059cba0(void* this, const uint32_t* v /*3 dwords*/, uint32_t tag);      // RET 8
//
//   this[0] = 0x0065E8D8 ; this[0x10] = this[0x14] = this[0x18] = 0 ;
//   this[4] = v[0] ; this[8] = v[1] ; this[0xC] = v[2] ;                // the source is read AFTER the clears (an overlapping source sees them)
//   this[0x1C] = 0x49742400 (1000000.0f) ; this[0x20] = tag ; return this ;     // EAX = ECX = this
// Verified in the function lab (tests/lab/FUN_0059cba0.cpp, including overlapping sources). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059cba0(void* self, void* /*edx*/, const void* v, uint32_t tag) {
    h2::wr<uint32_t>(self, 0, 0x0065E8D8u);
    h2::wr<uint32_t>(self, 0x10, 0u);
    h2::wr<uint32_t>(self, 0x14, 0u);
    h2::wr<uint32_t>(self, 0x18, 0u);
    const uint32_t x = h2::rd<uint32_t>(v, 0);
    h2::wr<uint32_t>(self, 4, x);
    const uint32_t y = h2::rd<uint32_t>(v, 4);
    h2::wr<uint32_t>(self, 8, y);
    const uint32_t z = h2::rd<uint32_t>(v, 8);
    h2::wr<uint32_t>(self, 0xC, z);
    h2::wr<uint32_t>(self, 0x1C, 0x49742400u);
    h2::wr<uint32_t>(self, 0x20, tag);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
}

} // namespace h2::impl
