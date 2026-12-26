// ZWINDOWS vtable slot 187 -- 0x004BD850 -- copy the two dwords at this->+0x70 and +0x74 into the caller's buffer.
//
//   void* __thiscall ZWINDOWS_vf187(ZWINDOWS* this, uint32_t out[2]);        // RET 4; RETURNS out (EAX = arg1; callers use it)
//
// Read, write, read, write in that order (so an output buffer overlapping the object behaves as in the original).
// The original leaves `out` (its first stack argument, loaded into EAX before the stores) in EAX; callers read it.
// Verified in the function lab (tests/lab/ZWINDOWS_vf187.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZWINDOWS_vf187(void* self, void* /*edx*/, void* out) {
    wr<uint32_t>(out, 0x0, rd<uint32_t>(self, 0x70));
    wr<uint32_t>(out, 0x4, rd<uint32_t>(self, 0x74));
    return out;
}

} // namespace h2::impl
