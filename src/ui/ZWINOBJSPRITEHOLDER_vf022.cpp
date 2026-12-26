// ZWINOBJSPRITEHOLDER::vf022 -- 0x005AE350 -- the first dword of the object vf23(key) returns, or 0 when it returns null.
//
//   uint32_t __thiscall ZWINOBJSPRITEHOLDER_vf022(ZWINOBJSPRITEHOLDER* this, uint32_t key);                                // RET 4
//
// p = this.vf23(key);  return p ? *(uint32_t*)p : 0;
// Verified in the function lab (tests/lab/ZWINOBJSPRITEHOLDER_vf022.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINOBJSPRITEHOLDER_vf022(void* self, void* /*edx*/, uint32_t key) {
    void* const p = h2::vcall<void*>(self, 23, key);
    if (p == nullptr) return 0;
    return rd<uint32_t>(p, 0);
}

} // namespace h2::impl
