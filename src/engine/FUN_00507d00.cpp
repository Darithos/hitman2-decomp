// FUN_00507d00 -- 0x00507D00 -- forward to the 2-argument worker 0x00507D20 with the second argument 0: `return 0x00507D20(this, a1, 0)`.
//
//   uint32_t __thiscall FUN_00507d00(void* this, uint32_t a1);   // RET 4; EAX = the worker's EAX (the last call before `ret`)
//
//   push 0 ; push a1 ; call 0x00507D20 ; ret 4      // the worker is __thiscall with TWO stack arguments (RET 8, reads ECX first): a1 first, then 0; ECX = this is still in ECX
//
// Callers (convention confirmed): 0x00506344 in 0x00506310 and 0x004F9069 in 0x004F9020, both `push eax ; mov ecx,edi ; call 0x00507D00` (one stack argument, ECX = this); the result is not used there.
// Callee-EAX (R1): 0x00507D20 writes all of EAX on every path (tools/audit_callee_eax.py: not leaky), so a plain call returns the right EAX; the worker is mocked by a pass-through in the lab anyway.
// Verified in the function lab (tests/lab/FUN_00507d00.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall FUN_00507d00(void* self, void* /*edx*/, uint32_t a1) {
    return h2::callThis<uint32_t>(0x00507D20, self, a1, 0u);
}

} // namespace h2::impl
