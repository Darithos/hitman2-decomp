// FUN_004130f0 -- 0x004130F0 (called from 0x0041307D with ECX = this) -- indexed float getter: `idx > 2 (unsigned) ? K : *(float*)(this + 0x5A + 4*idx)`, K = .rdata float 0x0063B7F0.
//
//   float __thiscall FUN_004130f0(void* this, uint32_t idx);  // RET 4; the float is left in ST0 (a plain FLD)
//
// Verified in the function lab (tests/lab/FUN_004130f0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/globals.h"

namespace h2::impl {

float __fastcall FUN_004130f0(void* self, void* /*edx*/, uint32_t idx) {
    if (idx > 2u) return h2::g<float>(0x0063B7F0);
    return h2::rd<float>(self, 0x5A + static_cast<uintptr_t>(idx) * 4);
}

} // namespace h2::impl
