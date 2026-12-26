// ZGROUP::vf056 -- 0x00440DE0 -- when bit 0 of this->0x14 is set, transform the vector at this->0x8 + 0x30 by the 3x3 matrix `m`, add `q`, and (if bit 2 or 3
// is set) hand the result and a second vector to vf127 of `target`.
//
//   uint32_t __thiscall ZGROUP_vf056(ZGROUP* this, void* target, uint32_t unused, const float* m, const float* q);   // RET 0x10 (arg 2 is not read); RETURNS EAX, callers use it
//
// EAX AT THE RET: the original loads `flags = this->0x14` into EAX at entry and never overwrites it on the two early exits (bit 0 clear; bits 2/3 clear), so those
// return `flags` (the dword at this->0x14, as read at entry); on the full path the last instruction is the vf127 call, so EAX = the result of that call.
//
// flags = this->0x14;  if (!(flags & 1)) return flags;       P = (float3*)(this->0x8 + 0x30);
// v1.x = (P.x*m[6] + P.y*m[3]) + P.z*m[0];   v1.y = (P.x*m[7] + P.y*m[4]) + P.z*m[1];   v1.z = P.z*m[2] + (P.x*m[8] + P.y*m[5]);    // stored as floats
// v1 += q (each component: float(v1 + q));   if (!(flags & 0xC)) return flags;
// v2 = (1,1,1) + float3 at (this->0x8 + 0x40)  (each: float(1.0 + x));   return target.vf127(m, &v1, &v2);
// All arithmetic is done at x87 (extended) precision with the sums associated exactly as above; v1 and v2 are 12-byte locals of the original (only their
// addresses are passed). Verified in the function lab (tests/lab/ZGROUP_vf056.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZGROUP_vf056(void* self, void* /*edx*/, void* target, uint32_t /*unused*/, const void* m, const void* q) {
    const uint32_t flags = rd<uint32_t>(self, 0x14);
    if ((flags & 1u) == 0) return flags;
    const void* const owner = rdp(self, 0x8);
    const double px = rd<float>(owner, 0x30), py = rd<float>(owner, 0x34), pz = rd<float>(owner, 0x38);
    auto M = [&](unsigned i) { return static_cast<double>(rd<float>(m, 4u * i)); };
    float v1[3];
    v1[0] = static_cast<float>((px * M(6) + py * M(3)) + pz * M(0));
    v1[1] = static_cast<float>((px * M(7) + py * M(4)) + pz * M(1));
    v1[2] = static_cast<float>(pz * M(2) + (px * M(8) + py * M(5)));
    for (unsigned k = 0; k < 3; ++k) v1[k] = static_cast<float>(static_cast<double>(v1[k]) + static_cast<double>(rd<float>(q, 4u * k)));
    if ((flags & 0xCu) == 0) return flags;
    float v2[3];
    for (unsigned k = 0; k < 3; ++k) v2[k] = static_cast<float>(1.0 + static_cast<double>(rd<float>(owner, 0x40 + 4u * k)));
    return h2::vcall<uint32_t>(target, 127, m, &v1[0], &v2[0]);
}

} // namespace h2::impl
