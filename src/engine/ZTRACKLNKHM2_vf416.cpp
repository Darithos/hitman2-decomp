// ZTRACKLNKHM2 vtable slot 416 -- 0x005096D0 -- bit 2 (0x04) of the byte at +0x7A3.
//
//   bool __thiscall ZTRACKLNKHM2_vf416(ZTRACKLNKHM2* this);                  // RET, bool in AL only
//
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf416.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZTRACKLNKHM2_vf416(void* self, void* /*edx*/) {
    return ((rd<uint8_t>(self, 0x7A3) >> 2) & 1) != 0;
}

} // namespace h2::impl
