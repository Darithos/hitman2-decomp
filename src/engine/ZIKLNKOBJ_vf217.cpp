// ZIKLNKOBJ::vf217 -- 0x00470AD0 -- fill a 16-bit result: low byte = a table byte for the index vf165 reports, high byte = 1 unless a dot product is below the constant at 0x0063B7F0.
//
//   uint16_t* __thiscall ZIKLNKOBJ_vf217(ZIKLNKOBJ* this, uint16_t* out, const void* q, const float* d);    // RET 0xC; RETURNS out (EAX = arg1 on both paths; callers use it)
//
// l1 = {q[0], q[1], q[2]} (raw dwords);  this.vf36(&l1);  idx = this.vf165(&l1);
// low = (idx == -1) ? 0 : *(uint8_t*)(this.vf170() + idx * 0x30 + 0x2F);
// o = this->0x8;  l2 = {o[0], o[1], o[2]} (raw dwords);  this.vf35(&l2);
// dot = (l2[2]*d[2] + l2[1]*d[1]) + l2[0]*d[0];                                                        // x87 / double, summed in that order
// *out = ((dot < K ? 0 : 1) << 8) | low;
// (l1, l2: 12-byte locals of the original, only their addresses are passed.) Verified in the function lab (tests/lab/ZIKLNKOBJ_vf217.cpp). Not hooked into the game.
#include <cmath>
#include <cstdint>
#include <cstring>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ZIKLNKOBJ_vf217(void* self, void* /*edx*/, void* out, const void* q, const void* d) {
    uint32_t l1[3];
    l1[0] = rd<uint32_t>(q, 0);
    l1[1] = rd<uint32_t>(q, 4);
    l1[2] = rd<uint32_t>(q, 8);
    h2::vcall<void>(self, 36, &l1[0]);
    const int32_t index = h2::vcall<int32_t>(self, 165, &l1[0]);
    uint8_t low = 0;
    if (index != -1) {
        void* const table = h2::vcall<void*>(self, 170);
        low = rd<uint8_t>(table, static_cast<uint32_t>(index) * 0x30u + 0x2Fu);
    }
    const void* const o = rdp(self, 0x8);
    uint32_t l2[3];
    l2[0] = rd<uint32_t>(o, 0);
    l2[1] = rd<uint32_t>(o, 4);
    l2[2] = rd<uint32_t>(o, 8);
    h2::vcall<void>(self, 35, &l2[0]);
    const double p2 = static_cast<double>(rd<float>(&l2[0], 8)) * static_cast<double>(rd<float>(d, 8));
    const double p1 = static_cast<double>(rd<float>(&l2[0], 4)) * static_cast<double>(rd<float>(d, 4));
    const double p0 = static_cast<double>(rd<float>(&l2[0], 0)) * static_cast<double>(rd<float>(d, 0));
    const double dot = (p2 + p1) + p0;
    const float k = rd<float>(reinterpret_cast<const void*>(static_cast<uintptr_t>(0x0063B7F0u)), 0);
    const uint16_t high = (dot < static_cast<double>(k)) ? 0u : 1u;
    wr<uint16_t>(out, 0, static_cast<uint16_t>((high << 8) | low));
    return out;                                                                                    // the original reloads `out` into EAX before the store and returns it
}

} // namespace h2::impl
