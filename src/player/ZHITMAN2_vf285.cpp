// ZHITMAN2 vtable slot 285 -- 0x0051E690 -- true when the byte at +0x125E is non-zero.
//
//   bool __thiscall ZHITMAN2_vf285(ZHITMAN2* this);                          // RET, bool in AL (the rest of EAX is not written)
//
// Verified in the function lab (tests/lab/ZHITMAN2_vf285.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZHITMAN2_vf285(void* self, void* /*edx*/) {
    return rd<uint8_t>(self, 0x125E) != 0;
}

} // namespace h2::impl
