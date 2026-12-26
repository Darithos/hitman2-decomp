// ZHM2BaseCamera_UpdateCameraPosition -- 0x004EEBB0 -- (hm2lookaroundcam.cpp) the do-nothing base implementation: returns false (AL = 0) and pops its three arguments.
//
//   uint32_t __thiscall ZHM2BaseCamera_UpdateCameraPosition(void* this, uint32_t a1, uint32_t a2, uint32_t a3 /*, EDX = entryEax*/);    // RET 12; ECX and the arguments are not read
//
//   `xor al,al ; ret 0xC`: only AL is written, so EAX = (caller's EAX & 0xFFFFFF00) | 0 = entryEax with AL cleared (the hook stub copies the caller's EAX into EDX).
//
// Vtable-only function (the sibling ZHM2Camera1stp_UpdateCameraPosition 0x004EC6B0 overrides it); no memory is touched, no call is made. The second parameter is spelled exactly entryEax.
// Verified in the function lab (tests/lab/ZHM2BaseCamera_UpdateCameraPosition.cpp). Not hooked into the game.
#include <cstdint>

namespace h2::impl {

uint32_t __fastcall ZHM2BaseCamera_UpdateCameraPosition(void* /*self*/, uint32_t entryEax, uint32_t /*a1*/, uint32_t /*a2*/, uint32_t /*a3*/) {
    return entryEax & 0xFFFFFF00u;
}

} // namespace h2::impl
