// ZHM2BinocularCamera_InitDistToOverlay -- 0x004EBB10 -- (hm2binocularcam.cpp) set both overlay distances (this+0x196 and this+0x192) to the float 480.0 (bits 0x43F00000).
//
//   uint32_t __thiscall ZHM2BinocularCamera_InitDistToOverlay(void* this);    // plain RET, no stack argument (reads ECX); EAX = 0x43F00000 (`mov eax,imm32`, all of EAX)
//
//   [this+0x196] = 0x43F00000 ; [this+0x192] = 0x43F00000 ; return 0x43F00000
//
// Decided from the asm (ECX read, plain RET, nothing pushed); vtable-only function (no direct caller). PS2 twin: ZHM2BinocularCamera::InitDistToOverlay.
// Verified in the function lab (tests/lab/ZHM2BinocularCamera_InitDistToOverlay.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZHM2BinocularCamera_InitDistToOverlay(void* self, void* /*edx*/) {
    h2::wr<uint32_t>(self, 0x196, 0x43F00000u);
    h2::wr<uint32_t>(self, 0x192, 0x43F00000u);
    return 0x43F00000u;
}

} // namespace h2::impl
