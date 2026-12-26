// ZTTFONT::vf151 -- 0x004C3D50 -- is vf149(a) non-zero?
//
//   bool __thiscall ZTTFONT_vf151(ZTTFONT* this, uint32_t a);                                          // RET 4; bool in AL
//
// return this.vf149(a) != 0;
// Verified in the function lab (tests/lab/ZTTFONT_vf151.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZTTFONT_vf151(void* self, void* /*edx*/, uint32_t a) {
    return h2::vcall<uint32_t>(self, 149, a) != 0;
}

} // namespace h2::impl
