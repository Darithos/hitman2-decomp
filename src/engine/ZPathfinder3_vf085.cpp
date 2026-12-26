// ZPathfinder3 vtable slot 85 -- 0x00598CC0 -- thin wrapper: call 0x00598CD0 (the pathfinder's per-frame update) with its single argument = 0 and return its result.
//
//   uint32_t __thiscall ZPathfinder3_vf085(ZPathfinder3* this);        // plain RET; EAX = the result of 0x00598CD0
//
// return thiscall 0x00598CD0(this, 0);       // push 0; call; ret -- ECX is passed through unchanged, the callee pops its one argument (RET 4)
// EAX AT THE RET: the callee's EAX unchanged. Callee-EAX rule checked: 0x00598CD0 (RET 4 on its single ret; its two tail jmps to 0x00598B50 happen with EAX freshly loaded) overwrites EAX
// completely (`mov eax,[esi+0x44]` at 0x00598D0C) on every path before any ret, so it never hands back our EAX and a plain call is exact (tools/audit_callee_eax.py: not leaky).
// Unchecked by the lab: the real callee's behaviour (mocked) - only the call, its argument and the returned EAX are compared.
// Verified in the function lab (tests/lab/ZPathfinder3_vf085.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZPathfinder3_vf085(void* self, void* /*edx*/) {
    return h2::callThis<uint32_t>(0x00598CD0, self, 0u);
}

} // namespace h2::impl
