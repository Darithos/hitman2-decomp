// ZScrollArea vtable slot 174 -- 0x004C28A0 -- half of the two floats at +0xB0/+0xB4 as a 3-vector (x, y, 0), through a scratch buffer, into the output.
//
//   uint32_t __thiscall ZScrollArea_vf174(ZScrollArea* this, float* out, float* scratch);   // RET 8; RETURNS the dword read from scratch[2] (callers use it)
//
// scratch[0] = (float at +0xB0) * 0.5 (the float at 0x0063B864);  e = bits of scratch[0];  y = (float at +0xB4, read AFTER the first store) * 0.5;
// scratch[2] = 0;  scratch[1] = y;  out[0] = e;  out[1] = scratch[1];  out[2] = scratch[2]. Stores and reads in exactly this order, so a scratch or output
// buffer that overlaps this object (or each other) behaves as in the original. The original leaves in EAX the dword it loads from scratch[2] as its last
// load (after the stores to out[0] / out[1], so an overlapping buffer shows through) and copies to out[2]; callers use it. Verified in the function lab
// (tests/lab/ZScrollArea_vf174.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZScrollArea_vf174(void* self, void* /*edx*/, void* out, void* scratch) {
    wr<float>(scratch, 0x0, static_cast<float>(static_cast<double>(rd<float>(self, 0xB0)) * 0.5f));
    const uint32_t e = rd<uint32_t>(scratch, 0x0);
    const double y = static_cast<double>(rd<float>(self, 0xB4)) * 0.5f;
    wr<uint32_t>(scratch, 0x8, 0);
    wr<float>(scratch, 0x4, static_cast<float>(y));
    wr<uint32_t>(out, 0x0, e);
    wr<uint32_t>(out, 0x4, rd<uint32_t>(scratch, 0x4));
    const uint32_t z = rd<uint32_t>(scratch, 0x8);
    wr<uint32_t>(out, 0x8, z);
    return z;
}

} // namespace h2::impl
