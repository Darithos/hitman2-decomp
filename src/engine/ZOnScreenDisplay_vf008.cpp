// ZOnScreenDisplay vtable slot 8 -- 0x00561DC0 -- re-initialise the display, mark it active (byte at +0x60D = 1) and (re)apply the current value at +0x615 through 0x00563540.
//
//   uint32_t __thiscall ZOnScreenDisplay_vf008(ZOnScreenDisplay* this);       // plain RET; EAX = the result of the LAST call (0x00563540)
//
// callThis(0x00563B10, this);                                  // set defaults
// callThis(0x00561F20, this);                                  // (re)load the layout
// v = *(uint32_t*)(this + 0x615);                              // read AFTER the two calls above (they may change it)
// *(uint8_t*)(this + 0x60D) = 1;
// return callThis(0x00563540, this, v);                        // RET 4; result passed straight through
//
// EAX at the RET is the 0x00563540 result. That callee writes ALL of EAX on every path (`mov eax,[ecx+0x615]` first; the exits leave EAX = [this+0x611] or [this+0x611]*0x2C),
// so there is no partial-EAX exposure and no preload thunk is needed (checked in the asm and with tools/audit_callee_eax.py).
// Verified in the function lab (tests/lab/ZOnScreenDisplay_vf008.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

using h2::rd;
using h2::wr;
using h2::rdp;

uint32_t __fastcall ZOnScreenDisplay_vf008(void* self, void* /*edx*/) {
    h2::callThis<uint32_t>(0x00563B10, self);
    h2::callThis<uint32_t>(0x00561F20, self);
    const uint32_t v = rd<uint32_t>(self, 0x615);
    wr<uint8_t>(self, 0x60D, 1);
    return h2::callThis<uint32_t>(0x00563540, self, v);
}

} // namespace h2::impl
