// ZLNKOBJ::vf151 -- 0x0047BD90 -- call vf150 with the three arguments and a zero-initialised 12-byte buffer.
//
//   uint32_t __thiscall ZLNKOBJ_vf151(ZLNKOBJ* this, uint32_t a, uint32_t b, uint32_t c);             // RET 0xC; RETURNS what vf150 returns in EAX (callers use it)
//
// uint32_t buf[3] = {0, 0, 0};  return this.vf150(a, b, c, &buf);
// Verified in the function lab (tests/lab/ZLNKOBJ_vf151.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZLNKOBJ_vf151(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    uint32_t buf[3] = {0, 0, 0};
    return h2::vcall<uint32_t>(self, 150, a, b, c, &buf[0]);
}

} // namespace h2::impl
