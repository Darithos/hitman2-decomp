// ZItem vtable slot 177 -- 0x004742F0 -- convert this->0x60 (a geometry reference) with the helper object kept at g_pSysInterface+0x98.
//
//   uint32_t __thiscall ZItem_vf177(ZItem* this);            // RET; EAX = the result of 0x00424330 (GeomRefToPtr)
//
// sys = [0x006A8C64];                                        // g_pSysInterface (global POINTER, used unchecked)
// return 0x00424330(sys->0x98 /*ECX*/, this->0x60);          // __thiscall, 1 stack arg
// Callee-EAX: 0x00424330 is `mov ecx,[ecx+4]; jmp 0x00428470`, and 0x00428470 writes the full EAX on both of its paths (0, or [eax+0x54]), so a plain call keeps the result.
// Global read: 0x006A8C64 (pointer; the test gives it a mock block). This is the typical shape of the ~540 tier-5 thunks that go through g_pSysInterface.
// Verified in the function lab (tests/lab/ZItem_vf177.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZItem_vf177(void* self, void* /*edx*/) {
    const uint32_t ref = h2::rd<uint32_t>(self, 0x60);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, helper, ref);
}

} // namespace h2::impl
