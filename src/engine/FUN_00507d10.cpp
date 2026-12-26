// FUN_00507d10 -- 0x00507D10 -- forward to the 2-argument worker 0x00507D20 with the FIRST argument 0: `return 0x00507D20(this, 0, a1)`.
//
//   uint32_t __thiscall FUN_00507d10(void* this, uint32_t a1);   // RET 4; EAX = the worker's EAX (the last call before `ret`)
//
//   push a1 ; push 0 ; call 0x00507D20 ; ret 4      // the worker is __thiscall with TWO stack arguments (RET 8, reads ECX first): 0 first, then a1; ECX = this is still in ECX
//
// Callers (convention confirmed): 0x004F96D7 (in Command: `push 0x68c838 ; mov ecx,esi ; call`), 0x00506364 / 0x00506370 / 0x0050637C in 0x00506310, 0x004FA574, 0x0056F150: one stack
// argument, ECX = this; the results are not used in the ones read.
// Callee-EAX (R1): 0x00507D20 writes all of EAX on every path (tools/audit_callee_eax.py: not leaky); the lab mocks it with a pass-through anyway.
// Verified in the function lab (tests/lab/FUN_00507d10.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00507d10(void* self, void* /*edx*/, uint32_t a1) {
    return h2::callThis<uint32_t>(0x00507D20, self, 0u, a1);
}

} // namespace h2::impl
