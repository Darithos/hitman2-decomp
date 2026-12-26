// ZGEOM vtable slot 55 (variant at 0x0053E9C0) -- a bare `jmp 0x0043D1D0`: TAIL CALL with ECX and the four stack arguments unchanged.
//
//   uint32_t __thiscall ZGEOM_vf055_0053E9C0(ZGEOM* this, uint32_t a, uint32_t b, uint32_t c, uint32_t d);   // callee RET 16; EAX = the callee's result, in full
//
// EAX AT THE RET: the callee (0x0043D1D0, `mov eax,[esp+0x10]` first, then the result of its own call 0x005BDE10) always writes EAX, so a plain call is enough.
// Verified in the function lab (tests/lab/ZGEOM_vf055_0053E9C0.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGEOM_vf055_0053E9C0(void* self, void* /*edx*/, uint32_t a, uint32_t b, uint32_t c, uint32_t d) {
    return h2::callThis<uint32_t>(0x0043D1D0, self, a, b, c, d);
}

} // namespace h2::impl
