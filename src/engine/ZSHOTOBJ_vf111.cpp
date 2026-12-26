// ZSHOTOBJ vtable slot 111 -- 0x004864C0 -- if the type word of the source object's +0xC object (dword at +0x23) is 0x200017, copy the dwords at +0x18 and +0x1C from the source into this;
// then tail-jump to 0x0043C870 (ZGEOM_vf111) with ECX = this.
//
//   uint32_t __thiscall ZSHOTOBJ_vf111(ZSHOTOBJ* this, void* a);                  // RET 4 (the jump target's); EAX = the callee's EAX
//
//   if (*(uint32_t*)(*(void**)(a+0xC) + 0x23) == 0x200017) {
//       *(uint32_t*)(this+0x18) = *(uint32_t*)(a+0x18);
//       *(uint32_t*)(this+0x1C) = *(uint32_t*)(a+0x1C);
//   }
//   return 0x0043C870(this, a);                                                   // tail call
//
// EAX AT THE RET: 0x0043C870 is `mov eax,[ecx] ; jmp [eax+0x4c]` (vtable slot 19 = ZGEOM_vf019 0x0043BEA0, RET 4), which overwrites EAX first, so the caller's EAX (= a at the jump) is irrelevant:
// a plain call is exact. One stack argument (a).
// Verified in the function lab (tests/lab/ZSHOTOBJ_vf111.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZSHOTOBJ_vf111(void* self, void* /*edx*/, void* a) {
    const void* const t = rdp(a, 0xC);
    if (rd<uint32_t>(t, 0x23) == 0x200017u) {
        wr<uint32_t>(self, 0x18, rd<uint32_t>(a, 0x18));
        wr<uint32_t>(self, 0x1C, rd<uint32_t>(a, 0x1C));
    }
    return h2::callThis<uint32_t>(0x0043C870, self, a);
}

} // namespace h2::impl
