// ZHM2OverlayCamera vtable slot 160 -- 0x004EF730 -- return the dword stored in the global 0x0068C298.
//
//   uint32_t __thiscall ZHM2OverlayCamera_vf160(ZHM2OverlayCamera* this);   // RET 0; EAX = [0x0068C298] (the full dword, read once)
//
// `this` is not used. Global: 0x0068C298 (4 bytes, read only; the pristine value is a constant address, the test randomises it).
// Verified in the function lab (tests/lab/ZHM2OverlayCamera_vf160.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZHM2OverlayCamera_vf160(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068C298);
}

} // namespace h2::impl
