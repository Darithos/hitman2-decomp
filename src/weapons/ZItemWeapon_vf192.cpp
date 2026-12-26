// ZItemWeapon vtable slot 192 -- 0x00476EF0 -- convert this->0x92 through g_pSysInterface+0x98 with 0x00424330 (GeomRefToPtr).
//
//   uint32_t __thiscall ZItemWeapon_vf192(ZItemWeapon* this);   // RET 0; EAX = the result of 0x00424330
//
// ref = this->0x92 (a dword at an unaligned offset);
// sys = [0x006A8C64];                                // g_pSysInterface (global POINTER, used unchecked)
// return 0x00424330(sys->0x98 /*ECX*/, ref);         // __thiscall, 1 stack arg
// Callee-EAX: 0x00424330 writes the full EAX on every path (same callee as src/items/ZItem_vf177.cpp).
// Global read: 0x006A8C64 (pointer; the test gives it a mock block).
// Verified in the function lab (tests/lab/ZItemWeapon_vf192.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemWeapon_vf192(void* self, void* /*edx*/) {
    const uint32_t ref = h2::rd<uint32_t>(self, 0x92);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, helper, ref);
}

} // namespace h2::impl
