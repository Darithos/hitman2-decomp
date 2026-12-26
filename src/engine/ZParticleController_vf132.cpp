// ZParticleController vtable slot 132 -- 0x00422480 -- clear bit 6 (0x40) of the flag dword at this+8 and report success in AL.
//
//   uint32_t __thiscall ZParticleController_vf132(ZParticleController* this, uint32_t a1);        // RET 4; a1 is unused
//
// *(uint32_t*)(this + 8) &= 0xFFFFFFBF;          // and dword ptr [ecx+8],0xFFFFFFBF
// AL = 1;                                        // mov al,1: ONLY AL is written, bits 8..31 of EAX stay the CALLER's EAX
// EAX AT THE RET: the original never writes bits 8..31, so the function returns the caller's EAX with the low byte replaced by 1 -> `entryEax` (the hook stub copies the caller's EAX into EDX
// for functions whose second parameter is named entryEax): (entryEax & 0xFFFFFF00) | 1.
// Verified in the function lab (tests/lab/ZParticleController_vf132.cpp), full 32-bit EAX compared through lab::EaxThunk. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZParticleController_vf132(void* self, uint32_t entryEax, uint32_t /*a1*/) {
    h2::wr<uint32_t>(self, 8, h2::rd<uint32_t>(self, 8) & 0xFFFFFFBFu);
    return (entryEax & 0xFFFFFF00u) | 1u;
}

} // namespace h2::impl
