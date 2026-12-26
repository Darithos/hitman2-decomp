// ConstrainedParticleSystem::SetParticlePos2 -- 0x004DF5A0 -- set the three position slots of one particle (+0x0C, +0x18 and +0x00) to the same 3-vector.
//
//   uint32_t __thiscall ConstrainedParticleSystem::SetParticlePos2(ConstrainedParticleSystem* this, int index, const uint32_t* pos);   // RET 8; RETURNS pos[2]
//
// rec = (this->+0x0F) + index * 0x34. Three raw copies of pos[0..2], in this order: to rec+0x0C, to rec+0x18 (array pointer read again), to rec+0x00
// (array pointer read again); every one is read, write, read, write, ... so a pos that overlaps the record sees the earlier stores.
// EAX: the last instruction that writes EAX is `mov eax,[eax+8]` in the third copy, i.e. the dword pos[2] as read at that moment (AFTER the third
// copy has already stored rec+0x00 and rec+0x04, so a pos that overlaps rec+0x00..0x07 gives the already-overwritten value); it is stored to rec+0x08
// and left in EAX. The function RETURNS that dword (raw bits); callers may read it.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_SetParticlePos2.cpp, EAX compared in full). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

static void cps_copy2(void* dst, const void* src) {
    wr<uint32_t>(dst, 0x0, rd<uint32_t>(src, 0x0));
    wr<uint32_t>(dst, 0x4, rd<uint32_t>(src, 0x4));
}

static void cps_copy3(void* dst, const void* src) {
    cps_copy2(dst, src);
    wr<uint32_t>(dst, 0x8, rd<uint32_t>(src, 0x8));
}

uint32_t __fastcall ConstrainedParticleSystem_SetParticlePos2(void* self, void* /*edx*/, int32_t index, const void* pos) {
    const uint32_t off = static_cast<uint32_t>(index) * 0x34u;
    cps_copy3(static_cast<uint8_t*>(rdp(self, 0x0F)) + off + 0x0C, pos);
    cps_copy3(static_cast<uint8_t*>(rdp(self, 0x0F)) + off + 0x18, pos);
    void* const dst = static_cast<uint8_t*>(rdp(self, 0x0F)) + off + 0x00;
    cps_copy2(dst, pos);
    const uint32_t last = rd<uint32_t>(pos, 0x8);
    wr<uint32_t>(dst, 0x8, last);
    return last;
}

} // namespace h2::impl
