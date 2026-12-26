// ZWINDOWS::vf201 -- 0x004BE180 -- pack three values into one dword and pass it to vf200, returning its result.
//
//   uint32_t __thiscall ZWINDOWS_vf201(ZWINDOWS* this, uint32_t a, uint32_t b, uint32_t c);            // RET 0xC; vf200's EAX is passed through
//
// return this.vf200((((a << 8) | b) << 8) | c);                                                        // no masking of the pieces
// Verified in the function lab (tests/lab/ZWINDOWS_vf201.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZWINDOWS_vf201(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    return h2::vcall<uint32_t>(self, 200, (((a << 8) | b) << 8) | c);
}

} // namespace h2::impl
