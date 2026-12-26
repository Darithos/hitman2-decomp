// ZParticleController vtable slot 111 -- 0x004468C0 -- copy from another object: the ZGEOM part (0x0043C870), then ask the source object a type question (its vtable slot 115).
//
//   uint32_t __thiscall ZParticleController_vf111(ZParticleController* this, ZParticleController* src);     // RET 4; EAX = the full EAX of the slot-115 virtual call
//
// 1. callThis(0x0043C870, this, src)                (ZGEOM_vf111: `mov eax,[ecx]; jmp [eax+0x4c]`, a thunk to this.vf19(src) that pops the one stack arg with RET 4; result ignored)
// 2. return src->vf115(0x002000E4)                  (vtable re-read from src AFTER step 1; slot 0x1CC/4 = 115 = IsKindOf, RET 4; its EAX is what the original returns)
//
// The original returns whatever EAX the virtual call leaves (callers may read it; the callee writes only AL of its answer, bits 8..31 are what it loaded first). The slot-115 target
// is 0x0043E880 in all known vtables; it starts with `mov eax,[ecx+0xc]`, so it writes EAX before it can leave the caller's and the vcall result never depends on the EAX at the call.
// Verified in the function lab (tests/lab/ZParticleController_vf111.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZParticleController_vf111(void* self, void* /*edx*/, void* src) {
    h2::callThis<uint32_t>(0x0043C870, self, src);
    return h2::vcall<uint32_t>(src, 115, 0x002000E4u);
}

} // namespace h2::impl
