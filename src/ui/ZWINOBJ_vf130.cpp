// ZWINOBJ::vf130 -- 0x004BAB00 -- call vf95 of `target` once per element of this's two parallel arrays.
//
//   uint32_t __thiscall ZWINOBJ_vf130(ZWINOBJ* this, void* target, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5);   // RET 0x14; EAX = the LAST value read of this->0x38 (callers use it)
//
// for (i = 0; i < this->0x38; ++i) target.vf95(this->0x3C[i], a2, a3, a4, a5, this->0x40 + 8*i);        // count and both array pointers are re-read every iteration
// return the count as last read (0 if it was 0 at entry; else the re-read after the final vf95 call, i.e. the value that ended the loop)
// Verified in the function lab (tests/lab/ZWINOBJ_vf130.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJ_vf130(void* self, void* /*edx*/, void* target, uint32_t a2, uint32_t a3, uint32_t a4, uint32_t a5) {
    uint32_t count = rd<uint32_t>(self, 0x38);
    if (count == 0) return count;
    uint32_t i = 0;
    do {
        const uint32_t elem = rd<uint32_t>(rdp(self, 0x3C), i * 4u);
        const void* const rec8 = reinterpret_cast<const void*>(static_cast<uintptr_t>(rd<uint32_t>(self, 0x40)) + i * 8u);
        h2::vcall<void>(target, 95, elem, a2, a3, a4, a5, rec8);
        ++i;
        count = rd<uint32_t>(self, 0x38);
    } while (i < count);
    return count;
}

} // namespace h2::impl
