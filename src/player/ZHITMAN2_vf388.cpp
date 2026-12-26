// ZHITMAN2 vtable slot 388 -- 0x0051A8E0 -- true when the object pointer at +0x1256 is non-null and the byte at its +0x478 is non-zero.
//
//   bool __thiscall ZHITMAN2_vf388(ZHITMAN2* this);                          // RET, bool in AL (upper EAX bits are the pointer's)
//
// Verified in the function lab (tests/lab/ZHITMAN2_vf388.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

bool __fastcall ZHITMAN2_vf388(void* self, void* /*edx*/) {
    void* p = rdp(self, 0x1256);
    return p != nullptr && rd<uint8_t>(p, 0x478) != 0;
}

} // namespace h2::impl
