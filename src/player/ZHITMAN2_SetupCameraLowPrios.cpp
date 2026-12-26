// ZHITMAN2_SetupCameraLowPrios -- 0x00520A90 -- depending on the current control mode (top of the mode stack, this+0x11F0) set the two low-priority camera floats at +0x11E5 / +0x11E9.
//
//   uint32_t __thiscall ZHITMAN2_SetupCameraLowPrios(void* this);  // plain RET, no stack argument; EAX = the mode [this+0x11F0] on every path (`mov eax,[ecx+0x11f0]`, never rewritten)
//
//   mode = [this+0x11F0];
//   if (mode == 3)      { [this+0x11E5] = 1000.0f (0x447A4000); [this+0x11E9] = 0.0f; }
//   else if (mode == 1) { [this+0x11E5] = 0.0f;                 [this+0x11E9] = 1000.0f; }
//   return mode;
//
// The two float slots sit at unaligned offsets (packed struct). Callers: FUN_005207F0, FUN_00520950, ClassInit2: methods, nothing pushed. No callee, no global.
// Verified in the function lab (tests/lab/ZHITMAN2_SetupCameraLowPrios.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHITMAN2_SetupCameraLowPrios(void* self, void* /*edx*/) {
    const uint32_t mode = h2::rd<uint32_t>(self, 0x11F0);
    if (mode == 3u) {
        h2::wr<uint32_t>(self, 0x11E5, 0x447A4000u);
        h2::wr<uint32_t>(self, 0x11E9, 0u);
        return mode;
    }
    if (mode == 1u) {
        h2::wr<uint32_t>(self, 0x11E5, 0u);
        h2::wr<uint32_t>(self, 0x11E9, 0x447A4000u);
    }
    return mode;
}

} // namespace h2::impl
