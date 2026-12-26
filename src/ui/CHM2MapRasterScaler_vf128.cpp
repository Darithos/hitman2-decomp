// CHM2MapRasterScaler vtable slot 128 -- 0x0053E9F0 -- return the dword global 0x0069199C.
//
//   uint32_t __thiscall CHM2MapRasterScaler_vf128(CHM2MapRasterScaler* this);     // RET; EAX = [0x0069199C] (the full dword)
//
// Globals read: 0x0069199C (4 bytes, value, read only). `this` is not used.
// Verified in the function lab (tests/lab/CHM2MapRasterScaler_vf128.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall CHM2MapRasterScaler_vf128(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0069199C);
}

} // namespace h2::impl
