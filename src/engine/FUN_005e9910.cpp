// FUN_005e9910 -- 0x005E9910 -- initialise an MD5 state: [this+0x14] = [this+0x10] = 0 (bit count), [this+0..0xC] = the MD5 constants 0x67452301, 0xEFCDAB89, 0x98BADCFE, 0x10325476.
//
//   uint32_t __thiscall FUN_005e9910(void* this);                   // plain RET, no stack argument; EAX = 0 (`xor eax,eax`, all of EAX)
//
// Verified in the function lab (tests/lab/FUN_005e9910.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall FUN_005e9910(void* self, void* /*edx*/) {
    wr<uint32_t>(self, 0x14, 0u);
    wr<uint32_t>(self, 0x10, 0u);
    wr<uint32_t>(self, 0x00, 0x67452301u);
    wr<uint32_t>(self, 0x04, 0xEFCDAB89u);
    wr<uint32_t>(self, 0x08, 0x98BADCFEu);
    wr<uint32_t>(self, 0x0C, 0x10325476u);
    return 0u;
}

} // namespace h2::impl
