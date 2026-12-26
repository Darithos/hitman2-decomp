// ZTRACKLNKHM2 vtable slot 424 -- 0x00509760 -- bit 6 (0x40) of the byte at +0x7A3.
//
//   bool __thiscall ZTRACKLNKHM2_vf424(ZTRACKLNKHM2* this);                  // RET, bool in AL only
//
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf424.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZTRACKLNKHM2_vf424(void* self, void* /*edx*/) {
    return ((rd<uint8_t>(self, 0x7A3) >> 6) & 1) != 0;
}

} // namespace h2::impl
