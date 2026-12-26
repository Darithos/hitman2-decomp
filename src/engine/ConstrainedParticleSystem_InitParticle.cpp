// ConstrainedParticleSystem::InitParticle -- 0x004DF880 -- initialise particle `index` (0x34-byte records, array at this->+0x0F) through 0x004DF050.
//
//   uint32_t __thiscall ConstrainedParticleSystem::InitParticle(ConstrainedParticleSystem* this, int index, const void* pos, const void* v24, float mass);   // RET 0x10
//
// if (index >= (int)[this+0x28]) return this;                 (signed compare; there is NO lower bound check: a negative index goes through)
// return 0x004DF050(rec = index * 0x34 + [this+0x0F], pos, v24, mass)       (__thiscall, 3 stack args; `mass` is passed as its raw 4 bytes)
//
// EAX: the early exit has `mov eax,ecx` (= this) as the only write to EAX, so it RETURNS this; otherwise the call is the last thing before `ret 0x10`: the function RETURNS the
// callee's result. The callee 0x004DF050 ends with `mov eax,[eax+8]` (a dword of its second vector) and no later write, so it writes EAX in full: a plain call is exact.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_InitParticle.cpp, EAX compared in full). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_InitParticle(void* self, void* /*edx*/, int32_t index, const void* pos, const void* v24, uint32_t massBits) {
    if (index >= rd<int32_t>(self, 0x28)) return static_cast<uint32_t>(reinterpret_cast<uintptr_t>(self));
    uint8_t* const rec = static_cast<uint8_t*>(rdp(self, 0x0F)) + static_cast<uint32_t>(index) * 0x34u;
    return h2::callThis<uint32_t>(0x004DF050, rec, pos, v24, massBits);
}

} // namespace h2::impl
