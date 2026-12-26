// ZROOM::vf219 -- 0x0044E4E0 -- bit 2 of the vf214 result.
//
//   bool __thiscall ZROOM_vf219(ZROOM* this);                                                         // RET, bool in AL
//
// return (this.vf214() >> 2) & 1;
// Verified in the function lab (tests/lab/ZROOM_vf219.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZROOM_vf219(void* self, void* /*edx*/) {
    return ((h2::vcall<uint32_t>(self, 214) >> 2) & 1u) != 0;
}

} // namespace h2::impl
