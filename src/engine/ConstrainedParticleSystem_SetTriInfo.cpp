// ConstrainedParticleSystem::SetTriInfo -- 0x004D8ED0 -- store the triangle count and the triangle index array pointer: +0x51 = count, +0x55 = ptr.
//
//   uint32_t __thiscall ConstrainedParticleSystem::SetTriInfo(ConstrainedParticleSystem* this, int count, int* tris);   // RET 8; RETURNS `count`
//
// EAX: the original loads its first stack argument (`count`) into EAX (mov eax,[esp+4]) and never changes it, so it returns `count` unchanged
// (the second argument, the pointer, goes through EDX); callers may read it. Verified in the function lab
// (tests/lab/ConstrainedParticleSystem_SetTriInfo.cpp, EAX compared in full). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ConstrainedParticleSystem_SetTriInfo(void* self, void* /*edx*/, uint32_t count, uint32_t tris) {
    wr<uint32_t>(self, 0x51, count);
    wr<uint32_t>(self, 0x55, tris);
    return count;
}

} // namespace h2::impl
