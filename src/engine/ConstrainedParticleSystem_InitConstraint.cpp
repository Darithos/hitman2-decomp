// ConstrainedParticleSystem::InitConstraint -- 0x004DF800 -- initialise constraint `index` (12-byte records, array at this->+0x13) from two particle indices.
//
//   uint32_t __thiscall ConstrainedParticleSystem::InitConstraint(ConstrainedParticleSystem* this, int index, int a, int b);   // RET 0xC
//
// if (index < 0 || index >= (int)[this+0x2C]) return index;          (signed compares: `test eax,eax; jl` and `cmp eax,[ecx+0x2C]; jge`)
// return 0x004DF0A0(constraint = [this+0x13] + index * 12, a, b, [this+0x0F])      (__thiscall, 3 stack args, C order a, b, particleArray)
//
// EAX: on the early exits the original has loaded `index` into EAX (`mov eax,[esp+4]`) and nothing else, so it RETURNS index; otherwise the call is the last thing it does before
// `ret 0xC`, so it RETURNS the callee's result. The callee 0x004DF0A0 ends with `call 0x004DF0C0; ret 0xC` and that routine starts with `mov eax,ecx` and never rewrites EAX
// (= the constraint pointer), so the result is a full EAX on its only path: a plain call is exact.
// Verified in the function lab (tests/lab/ConstrainedParticleSystem_InitConstraint.cpp, EAX compared in full). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_InitConstraint(void* self, void* /*edx*/, int32_t index, int32_t a, int32_t b) {
    if (index < 0) return static_cast<uint32_t>(index);
    if (index >= rd<int32_t>(self, 0x2C)) return static_cast<uint32_t>(index);
    const uint32_t particles = rd<uint32_t>(self, 0x0F);
    uint8_t* const constraint = static_cast<uint8_t*>(rdp(self, 0x13)) + static_cast<uint32_t>(index) * 12u;
    return h2::callThis<uint32_t>(0x004DF0A0, constraint, a, b, particles);
}

} // namespace h2::impl
