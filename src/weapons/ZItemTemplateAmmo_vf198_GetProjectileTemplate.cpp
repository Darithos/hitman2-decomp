// ZItemTemplateAmmo vtable slot 198 (GetProjectileTemplate) -- 0x004787F0 -- convert this->0x90 through g_pSysInterface+0x98 with 0x00424330 (GeomRefToPtr).
//
//   void __thiscall ZItemTemplateAmmo_vf198_GetProjectileTemplate(ZItemTemplateAmmo* this);   // RET 0; the original is void, but EAX is the result of 0x00424330
//
// ref = this->0x90;
// sys = [0x006A8C64];                                // g_pSysInterface (global POINTER, used unchecked)
// return 0x00424330(sys->0x98 /*ECX*/, ref);         // __thiscall, 1 stack arg; EAX of the callee is what the original returns (R1)
// Callee-EAX: 0x00424330 writes the full EAX on every path (same callee as src/items/ZItem_vf177.cpp).
// Global read: 0x006A8C64 (pointer; the test gives it a mock block).
// Verified in the function lab (tests/lab/ZItemTemplateAmmo_vf198_GetProjectileTemplate.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItemTemplateAmmo_vf198_GetProjectileTemplate(void* self, void* /*edx*/) {
    const uint32_t ref = h2::rd<uint32_t>(self, 0x90);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, helper, ref);
}

} // namespace h2::impl
