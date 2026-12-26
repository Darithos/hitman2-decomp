// ZPANEL::vf087 -- 0x004C0E30 -- vf9().vf70(a, b, 0); always returns 0.
//
//   uint32_t __thiscall ZPANEL_vf087(ZPANEL* this, uint32_t a, uint32_t b);                            // RET 8; always 0
//
// r = this.vf9();  r.vf70(a, b, 0);  return 0;
// Verified in the function lab (tests/lab/ZPANEL_vf087.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPANEL_vf087(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    void* const r = h2::vcall<void*>(self, 9);
    h2::vcall<void>(r, 70, a, b, 0u);
    return 0;
}

} // namespace h2::impl
