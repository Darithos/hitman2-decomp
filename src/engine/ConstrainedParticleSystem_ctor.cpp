// ConstrainedParticleSystem copy constructor -- 0x004D8FC0 -- copy every field of the particle system except the vtable, which ends up as the
// ConstrainedParticleSystem vtable (0x00653A4C).
//
//   ConstrainedParticleSystem* __thiscall ConstrainedParticleSystem_ctor(ConstrainedParticleSystem* this, const ConstrainedParticleSystem* src);   // RET 4, returns this
//
// The vptr is first set to the ParticleSystem vtable (0x00653A44), then the fields (all offsets from +0x04 to +0x61) are copied from src in the original's
// order and widths, then the vptr is set to 0x00653A4C. Verified in the function lab (tests/lab/ConstrainedParticleSystem_ctor.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

void* __fastcall ConstrainedParticleSystem_ctor(void* self, void* /*edx*/, const void* src) {
    wr<uint32_t>(self, 0x00, 0x00653A44u);
    wr<uint32_t>(self, 0x04, rd<uint32_t>(src, 0x04));
    wr<uint8_t>(self, 0x08, rd<uint8_t>(src, 0x08));
    wr<uint8_t>(self, 0x09, rd<uint8_t>(src, 0x09));
    wr<uint32_t>(self, 0x0A, rd<uint32_t>(src, 0x0A));
    wr<uint8_t>(self, 0x0E, rd<uint8_t>(src, 0x0E));
    wr<uint32_t>(self, 0x0F, rd<uint32_t>(src, 0x0F));
    wr<uint32_t>(self, 0x13, rd<uint32_t>(src, 0x13));
    wr<uint32_t>(self, 0x17, rd<uint32_t>(src, 0x17));
    wr<uint8_t>(self, 0x1B, rd<uint8_t>(src, 0x1B));
    for (uintptr_t off = 0x1C; off <= 0x34; off += 4) wr<uint32_t>(self, off, rd<uint32_t>(src, off));
    for (uintptr_t off = 0x38; off <= 0x40; off += 4) wr<uint32_t>(self, off, rd<uint32_t>(src, off));
    for (uintptr_t off = 0x44; off <= 0x4C; off += 4) wr<uint32_t>(self, off, rd<uint32_t>(src, off));
    wr<uint8_t>(self, 0x50, rd<uint8_t>(src, 0x50));
    for (uintptr_t off = 0x51; off <= 0x61; off += 4) wr<uint32_t>(self, off, rd<uint32_t>(src, off));
    wr<uint32_t>(self, 0x00, 0x00653A4Cu);
    return self;
}

} // namespace h2::impl
