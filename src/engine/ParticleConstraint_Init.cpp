// ParticleConstraint_Init -- 0x004DF0A0 -- ParticleConstraint::Init(int a, int b, Particle* c) (particle3.cpp): store the two particle indices, then compute the rest-distance with 0x004DF0C0.
//
//   uint32_t __thiscall ParticleConstraint_Init(void* this, uint32_t a, uint32_t b, uint32_t c);   // RET 0xC; EAX = the result of 0x004DF0C0 (all of EAX)
//
//   [this+0] = a;  [this+4] = b;
//   return 0x004DF0C0(this, c);                       // __thiscall, one stack argument (RET 4), reads ECX; result left in EAX (the original's last instruction before RET 0xC is the call)
//
// Callee-EAX: 0x004DF0C0 starts `sub esp,0x14 ; mov eax,ecx` and never writes EAX again: EAX = this on its only path (all of EAX), so a plain call keeps the result.
// PS2 twin: ParticleConstraint::Init (same shape). Verified in the function lab (tests/lab/ParticleConstraint_Init.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::wr;

uint32_t __fastcall ParticleConstraint_Init(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c) {
    wr<uint32_t>(self, 0x0, a);
    wr<uint32_t>(self, 0x4, b);
    return h2::callThis<uint32_t>(0x004DF0C0, self, c);
}

} // namespace h2::impl
