// ZGEOM vtable slot 30 -- 0x0043D190 -- thunk: forwards to the geometry's inner object, TAIL CALL `jmp 0x005BC560` with ECX = this->0x8.
//
//   uint32_t __thiscall ZGEOM_vf030(ZGEOM* this, void* a, void* b);   // callee pops 2 stack argument(s) (RET 8); EAX = the callee's result, in full
//
//   mov ecx,[ecx+8] ; jmp 0x005BC560          // FUN_005bc560 (RET 8)
//
// The original does not touch the stack arguments, so the callee sees exactly the caller's arguments and its RET n is the
// original's. EAX AT THE RET: the callee (read in its asm) writes all of EAX on every path (first instruction(s) or LEA/XOR/MOV EAX before every ret), so the entry EAX
// is never returned and a plain call is enough. Verified in the function lab (tests/lab/ZGEOM_vf030.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGEOM_vf030(void* self, void* /*edx*/, void* a, void* b) {
    return h2::callThis<uint32_t>(0x005BC560, h2::rdp(self, 8), a, b);
}

} // namespace h2::impl
