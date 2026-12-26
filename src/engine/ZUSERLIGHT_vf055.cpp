// ZUSERLIGHT::vf055 -- 0x00443CE0 -- light set-up forwarded to `t`; the calls depend on this->0x1C (0 or 1..2).
//
//   uint32_t __thiscall ZUSERLIGHT_vf055(ZUSERLIGHT* this, void* t, uint32_t a2, uint32_t a3, uint32_t a4);   // RET 0x10; RETURNS the EAX described below (callers use it)
//
// f = this->0x14;  if (!(f & 1)) return f;  e = (f >> 3) & 0xFFFFFF01;
// type = this->0x1C (unsigned):
//   1, 2: t.vf110(a3, a4, a2, e);  t.vf112(a3, a4, this->0x38, this->0x30);  return t.vf111(a3, a4, this->0x34, this->0x2C);
//   0   : t.vf115(a3, a4, a2, e);  w = {this->0x30 x3 (float)};  t.vf117(a3, a4, &w);  w = {this->0x2C x3};  return t.vf116(a3, a4, &w);
//   else: return f;
// (w is a 12-byte local of the original, only its address is passed.)
// EAX AUDIT: the original loads EAX = this->0x14 (the flag word f) first and nothing writes EAX again on the "bit 0 clear" path and on the "type > 2" path,
// so f is returned there (it is NOT the caller's entry EAX). On the other two paths the last instruction that writes EAX is the final virtual call
// (vf111 resp. vf116), whose result passes straight through; the x87 code in between (FLD / FSTP) writes no EAX (no FNSTSW). The results of the earlier
// calls are not used. Verified in the function lab (tests/lab/ZUSERLIGHT_vf055.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZUSERLIGHT_vf055(void* self, void* /*edx*/, void* t, uint32_t a2, uint32_t a3, uint32_t a4) {
    const uint32_t flags = rd<uint32_t>(self, 0x14);
    if ((flags & 1u) == 0) return flags;
    const uint32_t type = rd<uint32_t>(self, 0x1C);
    const uint32_t e = (flags >> 3) & 0xFFFFFF01u;
    if (type == 0) {
        h2::vcall<void>(t, 115, a3, a4, a2, e);
        float w[3];
        w[0] = w[1] = w[2] = rd<float>(self, 0x30);
        h2::vcall<void>(t, 117, a3, a4, static_cast<const void*>(&w[0]));
        w[0] = w[1] = w[2] = rd<float>(self, 0x2C);
        return h2::vcall<uint32_t>(t, 116, a3, a4, static_cast<const void*>(&w[0]));
    } else if (type <= 2u) {
        h2::vcall<void>(t, 110, a3, a4, a2, e);
        h2::vcall<void>(t, 112, a3, a4, rd<uint32_t>(self, 0x38), rd<uint32_t>(self, 0x30));
        return h2::vcall<uint32_t>(t, 111, a3, a4, rd<uint32_t>(self, 0x34), rd<uint32_t>(self, 0x2C));
    }
    return flags;
}

} // namespace h2::impl
