// ZHM2SniperCamera vtable slot 82 -- 0x004F3C20 -- call 0x004F3420(this, 1) and hand its result back.
//
//   uint32_t __thiscall ZHM2SniperCamera_vf082(ZHM2SniperCamera* this);      // RET 0; EAX = the result of 0x004F3420
//
//   push 1 ; call 0x004F3420 ; ret          (ECX = this passes through unchanged to the callee)
//   return 0x004F3420(this, 1);             // __thiscall, 1 stack arg (RET 4)
//
// EAX AT THE RET: the result of the call. 0x004F3420 writes EAX first thing (`mov eax,[ecx+0x1E0]`) and ends in the result of virtual calls through a pointer it loads
// (tools/audit_callee_eax.py: not leaky), so a plain call returns the same EAX; the original does not write EAX before the call, so no preload is needed.
// Verified in the function lab (tests/lab/ZHM2SniperCamera_vf082.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZHM2SniperCamera_vf082(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x004F3420, self, 1u);
}

} // namespace h2::impl
