// ZPathfinder3 vtable slot 87 -- 0x00598CA0 -- forwards its two stack arguments to 0x0043E7D0 (the ZGEOM implementation of the slot) and returns 0.
//
//   uint32_t __thiscall ZPathfinder3_vf087(ZPathfinder3* this, uint32_t a, uint32_t b);       // RET 8; EAX = 0 (always)
//
// 0x0043E7D0(this, a, b)      -- __thiscall, RET 8. NOTE: .calls.txt says "ecx=no" for it, but it only pushes its two arguments and calls 0x0043E820, which reads ECX first (`mov eax,[ecx+0x10]`):
//                                the original passes its OWN entry ECX straight through (no `mov ecx` before the call), so `this` must reach the call -> callThis, not callStd.
//                                The arguments go through unchanged and in the same order (the original loads [esp+8] and [esp+4] and pushes them back in the C order).
// return 0                    -- `xor eax,eax` right after the call: the callee's result is dead and EAX is written in full (uint32_t, not a bool).
// Verified in the function lab (tests/lab/ZPathfinder3_vf087.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZPathfinder3_vf087(void* self, void* /*edx*/, uint32_t a, uint32_t b) {
    h2::callThis<uint32_t>(0x0043E7D0, self, a, b);
    return 0u;
}

} // namespace h2::impl
