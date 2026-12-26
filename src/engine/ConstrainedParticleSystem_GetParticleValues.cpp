// ConstrainedParticleSystem::GetParticleValues -- 0x004DF550 -- read several values of particle `index` (0x34-byte records, array pointer at this+0x0F).
//
//   uint32_t __thiscall ConstrainedParticleSystem_GetParticleValues(ConstrainedParticleSystem* this, int index, float* pos, float* vec, float* val);
//                                                                       // RET 16; EAX = `val` (the fourth argument pointer, see below)
//
// off = index * 0x34;  (32-bit wrap-around)
// 1. callThis(0x004DF010, *(this+0x0F) + off, pos)          (copies the particle's +0x0C..+0x17 triple into pos; result ignored: EAX is overwritten below)
// 2. then, in this order, each array pointer RE-READ from this+0x0F (a callee or an overlapping store may have changed it):
//      a = *(this+0x0F) + off + 0x24;  v0 = *(a+0); vec[0] = v0;  vec[1] = *(a+4);  vec[2] = *(a+8);       (read, write, read, write, read, write)
//      *val = *(*(this+0x0F) + off + 0x30);                                                                  (array pointer read a third time)
// The copies are plain dword moves (mov), not FLD/FSTP, so they are bit-exact even for signalling NaNs.
//
// EAX AT THE RET: the original loads `mov eax,[esp+0x18]` (the 4th argument = `val`) right before `mov [eax],edx` and never changes EAX afterwards (pop edi / mov [eax],edx /
// pop esi / ret 0x10). It was `void` in the decompile but callers see `val` in EAX. The result of the 0x004DF010 call is overwritten and not returned.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_GetParticleValues.cpp, EAX compared in full, aliasing of the output pointers with the particle record and with
// this+0x0F exercised). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_GetParticleValues(void* self, void* /*edx*/, int32_t index, void* pos, void* vec, void* val) {
    const uint32_t off = static_cast<uint32_t>(index) * 0x34u;
    h2::callThis<uint32_t>(0x004DF010, reinterpret_cast<void*>(static_cast<uintptr_t>(rd<uint32_t>(self, 0x0F) + off)), pos);
    const uint32_t a = rd<uint32_t>(self, 0x0F) + off + 0x24u;                       // mov ecx,[edi+0xf] ; lea eax,[ecx+esi+0x24]
    const uint32_t v0 = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 0);        // mov edx,[ecx+esi+0x24]
    wr<uint32_t>(vec, 0, v0);
    const uint32_t v1 = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 4);
    wr<uint32_t>(vec, 4, v1);
    const uint32_t v2 = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(a)), 8);
    wr<uint32_t>(vec, 8, v2);
    const uint32_t w = rd<uint32_t>(reinterpret_cast<const void*>(static_cast<uintptr_t>(rd<uint32_t>(self, 0x0F) + off)), 0x30);
    wr<uint32_t>(val, 0, w);
    return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(val));
}

} // namespace h2::impl
