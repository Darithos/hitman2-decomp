// CHM2ButtonCustom vtable slot 217 -- 0x00534C70 -- return the dword global 0x00691330.
//
//   uint32_t __thiscall CHM2ButtonCustom_vf217(CHM2ButtonCustom* this);     // RET; EAX = [0x00691330] (the full dword)
//
// Globals read: 0x00691330 (4 bytes, value, read only). `this` is not used.
// Verified in the function lab (tests/lab/CHM2ButtonCustom_vf217.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall CHM2ButtonCustom_vf217(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x00691330);
}

} // namespace h2::impl
