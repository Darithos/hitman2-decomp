// ZHITMAN2::vf234 -- 0x0051F4E0 -- fill the 16-byte record at `out` for a kind: 2 -> {0x00472230, 0, 0, 0}, 6 -> {0x00521900, 0, 0, 0}, anything else -> the record the helper at 0x00470570 returns.
//
//   void* ZHITMAN2_vf234(ZHITMAN2* this /*unused*/, void* out, uint32_t kind);                         // RET 8; returns out (`this` is not read)
//
// if (kind == 2) { out[0] = 0x00472230;  out[1] = out[2] = out[3] = 0;  return out; }
// if (kind == 6) { out[0] = 0x00521900;  out[1] = out[2] = out[3] = 0;  return out; }
// rec = 0x00470570(&tmp, kind) [stdcall original code: tmp = {0, 0, 0, -1} for kinds other than 2];  out[0..3] = rec[0..3] (interleaved);  return out;
// Verified in the function lab (tests/lab/ZHITMAN2_vf234.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZHITMAN2_vf234(void* /*self*/, void* /*edx*/, void* out, uint32_t kind) {
    if (kind == 2u || kind == 6u) {
        wr<uint32_t>(out, 0x0, (kind == 2u) ? 0x00472230u : 0x00521900u);
        wr<uint32_t>(out, 0x4, 0);
        wr<uint32_t>(out, 0x8, 0);
        wr<uint32_t>(out, 0xC, 0);
        return out;
    }
    uint32_t tmp[4];
    const void* const rec = h2::callStd<const void*>(0x00470570u, &tmp[0], kind);
    wr<uint32_t>(out, 0x0, rd<uint32_t>(rec, 0x0));
    wr<uint32_t>(out, 0x4, rd<uint32_t>(rec, 0x4));
    wr<uint32_t>(out, 0x8, rd<uint32_t>(rec, 0x8));
    wr<uint32_t>(out, 0xC, rd<uint32_t>(rec, 0xC));
    return out;
}

} // namespace h2::impl
