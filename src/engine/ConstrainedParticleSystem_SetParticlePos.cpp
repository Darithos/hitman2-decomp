// ConstrainedParticleSystem::SetParticlePos -- 0x004DF180 -- set the position of particle `index` (calls the per-particle setter 0x004DEFB0 with flag 1).
//
//   uint32_t __thiscall ConstrainedParticleSystem_SetParticlePos(ConstrainedParticleSystem* this, int index, const float* pos);   // RET 8; EAX = the result of the 0x004DEFB0 call
//
// particle = *(uint32_t*)(this + 0x0F) + index * 0x34      (the particle array pointer is a packed dword at the odd offset 0x0F; 0x34 bytes per particle; 32-bit wrap-around)
// return callThis(0x004DEFB0, particle, pos, 1);           (__thiscall, 2 stack args, RET 8)
//
// EAX AT THE RET: the result of 0x004DEFB0. That callee begins `mov eax,ecx`, never writes EAX again and has a single `ret 8` (the x87 part and the pops don't touch it): on its only
// path it returns its ECX (the particle pointer) in the FULL EAX, independent of the EAX at the call. Plain call result = the original's EAX.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_SetParticlePos.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_SetParticlePos(void* self, void* /*edx*/, int32_t index, void* pos) {
    const uint32_t base = rd<uint32_t>(self, 0x0F);
    const uint32_t particle = base + static_cast<uint32_t>(index) * 0x34u;
    return h2::callThis<uint32_t>(0x004DEFB0, reinterpret_cast<void*>(static_cast<uintptr_t>(particle)), pos, 1u);
}

} // namespace h2::impl
