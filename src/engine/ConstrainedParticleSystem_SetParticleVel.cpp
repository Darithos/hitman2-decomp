// ConstrainedParticleSystem::SetParticleVel -- 0x004DF7E0 -- set the vector at +0x24 of particle `index` (0x34-byte records, array at this->+0x0F) through 0x004DF030.
//
//   uint32_t __thiscall ConstrainedParticleSystem::SetParticleVel(ConstrainedParticleSystem* this, int index, const void* vel);   // RET 8
//
// return 0x004DF030(rec, vel)      with rec = (this->+0x0F) + index * 0x34;   __thiscall, 1 stack arg; the callee copies vel[0..2] to rec+0x24..0x2F
//
// EAX: the call is the last thing the original does before `ret 8`, so the function RETURNS the callee's result. The callee (0x004DF030) writes EAX in full on its only path
// (`mov eax,[eax+8]`: the third dword of vel as it is read AFTER the first two stores), so a plain call is exact. Not void.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_SetParticleVel.cpp, EAX compared in full). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_SetParticleVel(void* self, void* /*edx*/, int32_t index, const void* vel) {
    uint8_t* const rec = static_cast<uint8_t*>(rdp(self, 0x0F)) + static_cast<uint32_t>(index) * 0x34u;
    return h2::callThis<uint32_t>(0x004DF030, rec, vel);
}

} // namespace h2::impl
