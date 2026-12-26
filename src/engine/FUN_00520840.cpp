// FUN_00520840 -- 0x00520840 -- ZHITMAN2 PushControlMode: push a control mode onto the 5-entry mode stack at this+0x11F0 (the old entries move one slot up, the oldest falls off).
//
//   uint32_t __thiscall FUN_00520840(void* this, uint32_t mode);   // RET 4; EAX = mode (`mov eax,[esp+8]` is the last write to EAX, all of EAX)
//
//   [this+0x1200] = [this+0x11FC]; [this+0x11FC] = [this+0x11F8]; [this+0x11F8] = [this+0x11F4]; [this+0x11F4] = [this+0x11F0];   // the 4-iteration copy loop, top down
//   [this+0x11F0] = mode;
//   return mode;
//
// Callers (FUN_00520740, ForceLookAroundMode, FUN_005207F0, ActivateCamera, ClassCommand, DragBody) call it as a method with one pushed argument. No callee, no global.
// Verified in the function lab (tests/lab/FUN_00520840.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall FUN_00520840(void* self, void* /*edx*/, uint32_t mode) {
    h2::wr<uint32_t>(self, 0x1200, h2::rd<uint32_t>(self, 0x11FC));
    h2::wr<uint32_t>(self, 0x11FC, h2::rd<uint32_t>(self, 0x11F8));
    h2::wr<uint32_t>(self, 0x11F8, h2::rd<uint32_t>(self, 0x11F4));
    h2::wr<uint32_t>(self, 0x11F4, h2::rd<uint32_t>(self, 0x11F0));
    h2::wr<uint32_t>(self, 0x11F0, mode);
    return mode;
}

} // namespace h2::impl
