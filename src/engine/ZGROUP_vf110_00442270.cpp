// ZGROUP vtable slot 110 (variant at 0x00442270) -- a bare `jmp 0x0043F860`: TAIL CALL with ECX and the one stack argument unchanged.
//
//   uint32_t __thiscall ZGROUP_vf110_00442270(ZGROUP* this, void* a);          // callee RET 4; EAX = the callee's result, in full
//
// EAX AT THE RET: the callee (0x0043F860, ZGROUP_vf110) ends with `call 0x005BF900` (which itself may write only AL) but the EAX it carries into that call is always
// written inside the callee first (every path goes through `call 0x005BF8E0`, which starts with `mov eax,[ecx+4]`), so the entry EAX can never reach the ret and a plain
// call is enough. Verified in the function lab (tests/lab/ZGROUP_vf110_00442270.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZGROUP_vf110_00442270(void* self, void* /*edx*/, void* a) {
    return h2::callThis<uint32_t>(0x0043F860, self, a);
}

} // namespace h2::impl
