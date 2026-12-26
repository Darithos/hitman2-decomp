// FUN_0059cb80 -- 0x0059CB80 -- copy the three dwords at this+0x10 into an output triple and return it (timeslicing.h).
//
//   void* __thiscall FUN_0059cb80(void* this, uint32_t* out);      // RET 4
//
//   out[0] = this[0x10] ; out[1] = this[0x14] ; out[2] = this[0x18] ; return out ;     // EAX = out (`mov eax,[esp+4]`, never overwritten)
// Verified in the function lab (tests/lab/FUN_0059cb80.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_0059cb80(void* self, void* /*edx*/, void* out) {
    const uint32_t x = h2::rd<uint32_t>(self, 0x10);
    h2::wr<uint32_t>(out, 0, x);
    const uint32_t y = h2::rd<uint32_t>(self, 0x14);
    h2::wr<uint32_t>(out, 4, y);
    const uint32_t z = h2::rd<uint32_t>(self, 0x18);
    h2::wr<uint32_t>(out, 8, z);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(out));
}

} // namespace h2::impl
