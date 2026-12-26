// ConstrainedParticleSystem::SetParticleValues -- 0x004D8F00 -- copy two 3-vectors into a particle record (0x34 bytes each, array at this->+0x0F).
//
//   void* __thiscall ConstrainedParticleSystem::SetParticleValues(ConstrainedParticleSystem* this, int index, const uint32_t* v1, const uint32_t* v2);   // RET 0xC
//
// rec = (this->+0x0F) + index * 0x34;  rec+0x0C..0x17 = v1[0..2];  then the array pointer is read AGAIN and  rec+0x24..0x2F = v2[0..2]. Every copy is
// read, write, read, write, ... in order.
// EAX: the original leaves the destination pointer of the second copy in EAX (lea eax,[ecx+eax+0x24], built from the SECOND read of the array
// pointer) and never touches it again, so it RETURNS &rec2[0x24] (a pointer into the particle array); callers may read it.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_SetParticleValues.cpp, EAX compared in full). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ConstrainedParticleSystem_SetParticleValues(void* self, void* /*edx*/, int32_t index, const void* v1, const void* v2) {
    const uint32_t off = static_cast<uint32_t>(index) * 0x34u;
    uint8_t* rec = static_cast<uint8_t*>(rdp(self, 0x0F)) + off;
    wr<uint32_t>(rec, 0x0C, rd<uint32_t>(v1, 0x0));
    wr<uint32_t>(rec, 0x10, rd<uint32_t>(v1, 0x4));
    wr<uint32_t>(rec, 0x14, rd<uint32_t>(v1, 0x8));
    uint8_t* rec2 = static_cast<uint8_t*>(rdp(self, 0x0F)) + off;
    wr<uint32_t>(rec2, 0x24, rd<uint32_t>(v2, 0x0));
    wr<uint32_t>(rec2, 0x28, rd<uint32_t>(v2, 0x4));
    wr<uint32_t>(rec2, 0x2C, rd<uint32_t>(v2, 0x8));
    return rec2 + 0x24;
}

} // namespace h2::impl
