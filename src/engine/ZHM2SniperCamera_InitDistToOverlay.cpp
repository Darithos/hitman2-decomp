// ZHM2SniperCamera_InitDistToOverlay -- 0x004F34F0 -- (hm2snipercam.cpp) set both overlay distances (this+0x1B6 and this+0x1B2) to the float 495.0 (bits 0x43F78000).
//
//   uint32_t __thiscall ZHM2SniperCamera_InitDistToOverlay(void* this);    // plain RET, no stack argument (reads ECX); EAX = 0x43F78000 (`mov eax,imm32`, all of EAX)
//
//   [this+0x1B6] = 0x43F78000 ; [this+0x1B2] = 0x43F78000 ; return 0x43F78000
//
// Decided from the asm (ECX read, plain RET, nothing pushed); vtable-only function (no direct caller). PS2 twin: ZHM2SniperCamera::InitDistToOverlay.
// Verified in the function lab (tests/lab/ZHM2SniperCamera_InitDistToOverlay.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHM2SniperCamera_InitDistToOverlay(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x1B6, 0x43F78000u);
    h2::wr<uint32_t>(self, 0x1B2, 0x43F78000u);
    return 0x43F78000u;
}

} // namespace h2::impl
