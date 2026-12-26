// ZGEOM vtable slot 48 -- 0x0043D200 -- thunk: forwards to the geometry's inner object, TAIL CALL `jmp 0x005BC210` with ECX = this->0x8.
//
//   uint32_t __thiscall ZGEOM_vf048(ZGEOM* this, uint32_t a);   // callee pops 1 stack argument(s) (RET 4); EAX = the callee's result, in full
//
//   mov ecx,[ecx+8] ; jmp 0x005BC210          // FUN_005bc210 (RET 4); the original reloads the stack argument into EAX and stores it back unchanged
//
// The original does not touch the stack arguments (apart from the reload/store of the one argument), so the callee sees exactly the caller's arguments and its RET n is the
// original's. EAX AT THE RET: the callee (read in its asm) writes all of EAX on every path (first instruction(s) or LEA/XOR/MOV EAX before every ret), so the entry EAX
// is never returned and a plain call is enough. Verified in the function lab (tests/lab/ZGEOM_vf048.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGEOM_vf048(void* self, void* /*edx*/, uint32_t a) {
    return h2::callThis<uint32_t>(0x005BC210, h2::rdp(self, 8), a);
}

} // namespace h2::impl
