// ZGEOM vtable slot 9 -- 0x0043EDE0 -- returns the "owner" of the geometry's inner object: if inner->0x50 is non-null, TAIL CALL `jmp 0x005BDA20`, else 0.
//
//   uint32_t __thiscall ZGEOM_vf009(ZGEOM* this);          // no stack arguments (callee RET 0); EAX = 0 or the callee's result, in full
//
//   ecx = this->0x8 ; eax = [ecx+0x50] ; if (eax == 0) return 0 (`xor eax,eax`) ; jmp 0x005BDA20 (ECX = this->0x8, no arguments)
//
// EAX AT THE RET: 0 on the null path; otherwise FUN_005bda20, which starts with `mov eax,[ecx+0x50]` and then returns that value or [value+0x54] on every path (EAX is
// always fully written; the EAX the original holds at the jump is overwritten), so a plain call is enough. Verified in the function lab (tests/lab/ZGEOM_vf009.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGEOM_vf009(void* self, void* /*edx*/) {
    const void* const inner = h2::rdp(self, 8);
    if (h2::rd<uint32_t>(inner, 0x50) == 0) return 0u;
    return h2::callThis<uint32_t>(0x005BDA20, inner);
}

} // namespace h2::impl
