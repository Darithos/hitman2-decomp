// ZHM2CameraClass vtable slot 160 -- 0x004ED650 -- return the dword global 0x0068C098.
//
//   uint32_t __thiscall ZHM2CameraClass_vf160(ZHM2CameraClass* this);     // RET; `this` is not used
//
// return g_0068C098;                       // `mov eax,[0x0068C098]; ret`: EAX = the full dword of the global
//
// Global read: 0x0068C098 (.data, 4 bytes, read only). Verified in the function lab (tests/lab/ZHM2CameraClass_vf160.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall ZHM2CameraClass_vf160(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0068C098);
}

} // namespace h2::impl
