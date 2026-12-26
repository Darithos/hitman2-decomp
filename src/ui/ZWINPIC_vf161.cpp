// ZWINPIC_vf161 -- 0x004C4B00 -- dispatch a 16-bit code against six 16-bit fields of this (+0x72, +0x76, +0x78, +0x7A, +0x7C, +0x82), calling vf34..vf38; always returns 0.
//
//   int32_t __thiscall ZWINPIC_vf161(ZWINPIC* this, uint32_t code, float* out);                       // RET 8; always 0
//
// c = (uint16_t)code;
// == +0x72: *out = this.vf34();        == +0x76: this.vf35(out);        == +0x78: this.vf36();        == +0x7A: this.vf37(1);        == +0x7C: this.vf37(0);        == +0x82: this.vf38();
// (the first matching field wins; the fields are unaligned words.) Verified in the function lab (tests/lab/ZWINPIC_vf161.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

int32_t __fastcall ZWINPIC_vf161(void* self, void* /*edx*/, uint32_t code, void* out) {
    const uint16_t c = static_cast<uint16_t>(code);
    if (c == rd<uint16_t>(self, 0x72)) {
        const float f = h2::vcall<float>(self, 34);
        wr<float>(out, 0, f);
        return 0;
    }
    if (c == rd<uint16_t>(self, 0x76)) {
        h2::vcall<void>(self, 35, out);
        return 0;
    }
    if (c == rd<uint16_t>(self, 0x78)) {
        h2::vcall<void>(self, 36);
        return 0;
    }
    if (c == rd<uint16_t>(self, 0x7A)) {
        h2::vcall<void>(self, 37, 1u);
        return 0;
    }
    if (c == rd<uint16_t>(self, 0x7C)) {
        h2::vcall<void>(self, 37, 0u);
        return 0;
    }
    if (c == rd<uint16_t>(self, 0x82)) h2::vcall<void>(self, 38);
    return 0;
}

} // namespace h2::impl
