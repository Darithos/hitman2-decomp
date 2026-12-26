// CHM2ButtonCustom vtable slot 211 -- 0x00534BE0 -- return the dword global 0x0069127C.
//
//   uint32_t __thiscall CHM2ButtonCustom_vf211(CHM2ButtonCustom* this);     // RET; EAX = [0x0069127C] (the full dword)
//
// Globals read: 0x0069127C (4 bytes, value, read only). `this` is not used.
// Verified in the function lab (tests/lab/CHM2ButtonCustom_vf211.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall CHM2ButtonCustom_vf211(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x0069127C);
}

} // namespace h2::impl
