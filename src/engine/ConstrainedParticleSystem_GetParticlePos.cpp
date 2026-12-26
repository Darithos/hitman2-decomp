// ConstrainedParticleSystem::GetParticlePos -- 0x004DF4C0 -- copy the position of particle `index` into `out` (calls the per-particle getter 0x004DF010).
//
//   uint32_t __thiscall ConstrainedParticleSystem_GetParticlePos(ConstrainedParticleSystem* this, int index, float* out);   // RET 8; EAX = the result of the 0x004DF010 call (= out)
//
// particle = *(uint32_t*)(this + 0x0F) + index * 0x34      (packed dword at the odd offset 0x0F; 0x34 bytes per particle; 32-bit wrap-around)
// return callThis(0x004DF010, particle, out);              (__thiscall, 1 stack arg, RET 4)
//
// EAX AT THE RET: the result of 0x004DF010. That callee is `mov edx,[ecx+0xc]; mov eax,[esp+4]; ...stores...; ret 4` -- it loads its argument into EAX before anything else and has a
// single ret, so on its only path EAX = its stack argument (`out`) in full, independent of the EAX at the call. Plain call result = the original's EAX.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_GetParticlePos.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_GetParticlePos(void* self, void* /*edx*/, int32_t index, void* out) {
    const uint32_t base = rd<uint32_t>(self, 0x0F);
    const uint32_t particle = base + static_cast<uint32_t>(index) * 0x34u;
    return h2::callThis<uint32_t>(0x004DF010, reinterpret_cast<void*>(static_cast<uintptr_t>(particle)), out);
}

} // namespace h2::impl
