// ZHITMAN2_PopControlMode -- 0x00520870 -- pop the control-mode stack at this+0x11F0 (3 of the 5 entries move down one slot) and return the mode that was on top.
//
//   uint32_t __thiscall ZHITMAN2_PopControlMode(void* this);       // plain RET, no stack argument; EAX = the old [this+0x11F0] (`mov eax,[ecx+0x11f0]`, all of EAX)
//
//   old = [this+0x11F0];
//   [this+0x11F0] = [this+0x11F4]; [this+0x11F4] = [this+0x11F8]; [this+0x11F8] = [this+0x11FC];   // [this+0x11FC] keeps its value
//   return old;
//
// Callers (DeactivateCamera, FUN_00520820, ClassCommand, DragBody) call it as a method, nothing pushed. No callee, no global.
// Verified in the function lab (tests/lab/ZHITMAN2_PopControlMode.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_PopControlMode(void* self, void* /*edx*/) {
    const uint32_t top = h2::rd<uint32_t>(self, 0x11F0);
    h2::wr<uint32_t>(self, 0x11F0, h2::rd<uint32_t>(self, 0x11F4));
    const uint32_t b = h2::rd<uint32_t>(self, 0x11F8);
    const uint32_t c = h2::rd<uint32_t>(self, 0x11FC);
    h2::wr<uint32_t>(self, 0x11F4, b);
    h2::wr<uint32_t>(self, 0x11F8, c);
    return top;
}

} // namespace h2::impl
