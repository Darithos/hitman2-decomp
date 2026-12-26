// ZSHAPE::vf139 -- 0x00451D90 -- call vf141 with a scratch 12-byte result buffer and the two arguments; the buffer is not used afterwards.
//
//   uint32_t __thiscall ZSHAPE_vf139(ZSHAPE* this, uint32_t a, uint32_t b);                           // RET 8; RETURNS the result of the vf141 call (callers use it)
//
// uint32_t scratch[3];  return this.vf141(&scratch, a, b);                   // vf141 returns a 12-byte value through the hidden pointer
// EAX at the ret is whatever vf141 left there (the real vf141 returns the hidden pointer = the address of the original's own dead scratch buffer).
// Verified in the function lab (tests/lab/ZSHAPE_vf139.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSHAPE_vf139(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    uint32_t scratch[3];
    return h2::vcall<uint32_t>(self, 141, &scratch[0], a, b);
}

} // namespace h2::impl
