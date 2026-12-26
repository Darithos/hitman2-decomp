// ZTRACKLNKHM2 vtable slot 409 -- 0x005096C0 -- bit 4 (0x10) of the byte at +0x7A3.
//
//   bool __thiscall ZTRACKLNKHM2_vf409(ZTRACKLNKHM2* this);                  // RET, bool in AL only
//
// Verified in the function lab (tests/lab/ZTRACKLNKHM2_vf409.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZTRACKLNKHM2_vf409(void* self, void* /*edx*/) {
    return ((rd<uint8_t>(self, 0x7A3) >> 4) & 1) != 0;
}

} // namespace h2::impl
