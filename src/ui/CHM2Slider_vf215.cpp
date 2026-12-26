// CHM2Slider vtable slot 215 -- 0x00534630 -- convert this->0x20 with the helper object kept at g_pSysInterface+0x98 (the same shape as ZItem_vf177).
//
//   uint32_t __thiscall CHM2Slider_vf215(CHM2Slider* this);     // RET; EAX = the result of 0x00424330 (GeomRefToPtr)
//
// v = this->0x20;                                              // read before the global
// sys = [0x006A8C64];                                          // g_pSysInterface (global POINTER, used unchecked)
// return 0x00424330(sys->0x98 /*ECX*/, v);                     // __thiscall, 1 stack arg, RET 0 (the callee pops it)
// Callee-EAX: 0x00424330 is `mov ecx,[ecx+4]; jmp 0x00428470`, and 0x00428470 writes the full EAX on every path (see ZItem_vf177.cpp), so a plain call keeps the result.
// Globals read: 0x006A8C64 (pointer; the test gives it a mock block).
// Verified in the function lab (tests/lab/CHM2Slider_vf215.cpp), full EAX compared. Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall CHM2Slider_vf215(void* self, void* /*edx*/) {
    const uint32_t v = h2::rd<uint32_t>(self, 0x20);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, helper, v);
}

} // namespace h2::impl
