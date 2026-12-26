// CHM2ButtonCustom vtable slot 215 -- 0x00534C40 -- return the dword global 0x006912F4.
//
//   uint32_t __thiscall CHM2ButtonCustom_vf215(CHM2ButtonCustom* this);     // RET; EAX = [0x006912F4] (the full dword)
//
// Globals read: 0x006912F4 (4 bytes, value, read only). `this` is not used.
// Verified in the function lab (tests/lab/CHM2ButtonCustom_vf215.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"

namespace h2::impl {

uint32_t __fastcall CHM2ButtonCustom_vf215(void* /*self*/, void* /*edx*/) {
    return h2::g<uint32_t>(0x006912F4);
}

} // namespace h2::impl
