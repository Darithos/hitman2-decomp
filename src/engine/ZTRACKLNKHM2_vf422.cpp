// ZTRACKLNKHM2 vtable slot 422 -- 0x00509750 -- bit 1 (0x02) of the byte at +0x7A4.
//
//   bool __thiscall ZTRACKLNKHM2_vf422(ZTRACKLNKHM2* this);                  // RET, bool in AL only
//
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf422.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZTRACKLNKHM2_vf422(void* self, void* /*edx*/) {
    return ((rd<uint8_t>(self, 0x7A4) >> 1) & 1) != 0;
}

} // namespace h2::impl
