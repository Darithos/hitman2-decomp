// ZGEOM vtable slot 29 -- 0x0043D180 -- thunk: forwards to the geometry's inner object, TAIL CALL `jmp 0x005BC500` with ECX = this->0x8.
//
//   uint32_t __thiscall ZGEOM_vf029(ZGEOM* this, void* a);   // callee pops 1 stack argument(s) (RET 4); EAX = the callee's result, in full
//
//   mov ecx,[ecx+8] ; jmp 0x005BC500          // FUN_005bc500 (RET 4)
//
// The original does not touch the stack arguments, so the callee sees exactly the caller's arguments and its RET n is the
// original's. EAX AT THE RET: the callee (read in its asm) writes all of EAX on every path (first instruction(s) or LEA/XOR/MOV EAX before every ret), so the entry EAX
// is never returned and a plain call is enough. Verified in the function lab (tests/lab/ZGEOM_vf029.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGEOM_vf029(void* self, void* /*edx*/, void* a) {
    return h2::callThis<uint32_t>(0x005BC500, h2::rdp(self, 8), a);
}

} // namespace h2::impl
