// ConstrainedParticleSystem::SetParticleOldPos -- 0x004DF490 -- copy a 3-vector (raw dwords) into the "old position" field +0x18..0x23 of a particle
// (0x34-byte records, array at this->+0x0F).
//
//   void* __thiscall ConstrainedParticleSystem::SetParticleOldPos(ConstrainedParticleSystem* this, int index, const uint32_t* src);   // RET 8; RETURNS &rec[0x18]
//
// Read, write, read, write, ... in that order.
// EAX: the original computes the destination pointer in EAX (lea eax,[eax+ecx+0x18] = (this->+0x0F) + index*0x34 + 0x18) and never overwrites it, so it
// RETURNS that destination pointer (pointer into the particle array, computed from the array pointer read ONCE before the copy); callers may read it.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_SetParticleOldPos.cpp, EAX compared in full). HOOKED in the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ConstrainedParticleSystem_SetParticleOldPos(void* self, void* /*edx*/, int32_t index, const void* src) {
    uint8_t* rec = static_cast<uint8_t*>(rdp(self, 0x0F)) + static_cast<uint32_t>(index) * 0x34u;
    wr<uint32_t>(rec, 0x18, rd<uint32_t>(src, 0x0));
    wr<uint32_t>(rec, 0x1C, rd<uint32_t>(src, 0x4));
    wr<uint32_t>(rec, 0x20, rd<uint32_t>(src, 0x8));
    return rec + 0x18;
}

} // namespace h2::impl
