// ZWINDOW vtable slot 177 -- 0x004C3F70 -- convert this->0x60 (a geometry reference) with the helper object kept at g_pSysInterface+0x98.
//
//   uint32_t __thiscall ZWINDOW_vf177(ZWINDOW* this);            // RET; EAX = the result of 0x00424330 (GeomRefToPtr)
//
// ref = this->0x60;                                          // mov eax,[ecx+0x60] (read before the global)
// sys = [0x006A8C64];                                        // g_pSysInterface (global POINTER, used unchecked)
// return 0x00424330(sys->0x98 /*ECX*/, ref);                 // __thiscall, 1 stack arg (RET 4); plain RET: the result stays in EAX
// Callee-EAX: 0x00424330 = `mov ecx,[ecx+4]; jmp 0x00428470`. Every path below it ends with a full EAX write (0x00428470 -> 0x00428400 -> xor / a load /
// 0x00472240 = `mov eax,[ecx+4]`), so no path returns the caller's EAX and a plain call is exact (same argument as ZItem_vf177).
// Global read: 0x006A8C64 (pointer; the test gives it a mock block). Verified in the function lab (tests/lab/ZWINDOW_vf177.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"
#include "h2/vcall.h"

namespace h2::impl {

uint32_t __fastcall ZWINDOW_vf177(void* self, void* /*edx*/) {
    const uint32_t ref = h2::rd<uint32_t>(self, 0x60);
    const void* const helper = h2::rdp(h2::gp(0x006A8C64), 0x98);
    return h2::callThis<uint32_t>(0x00424330, helper, ref);
}

} // namespace h2::impl
