// ZCloth vtable slot 7 -- 0x00435EF0 -- call 0x0043BC70 on this, then the 1057-byte routine 0x00435F20 on this with argument 0; return the latter's result.
//
//   uint32_t __thiscall ZCloth_vf007(ZCloth* this);        // plain RET (no stack arguments); EAX = the result of the last call (0x00435F20), see below
//
// 0x0043BC70(this)       (__thiscall, no stack args; its result is dead: the next instruction sequence overwrites EAX)
// return 0x00435F20(this, 0)   (__thiscall, RET 4, 1 stack arg = 0; its EAX stays in EAX at the RET: the function is NOT void)
//
// EAX AT THE RET: the result of 0x00435F20. That callee has a single RET and its EAX comes from the last call it makes (0x005ADE90 on a local object, after the SEH
// unwinding setup) and never depends on its entry EAX (checked in the asm and by tools/audit_callee_eax.py), so a plain C++ call returns exactly what the original returns.
// 0x0043BC70 DOES return without writing EAX on its short paths (`mov ecx,[ecx+8] ... ret`), but its result is not used (EAX is overwritten by the next call's result).
// Verified in the function lab (tests/lab/ZCloth_vf007.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZCloth_vf007(void* self, void* /*edx*/) {
    h2::callThis<void>(0x0043BC70, self);
    return h2::callThis<uint32_t>(0x00435F20, self, 0u);
}

} // namespace h2::impl
