// ZBoid vtable slot 206 -- 0x004F7C20 -- return this->0x121 unless g_pSysInterface->0x189C is zero.
//
//   uint32_t __thiscall ZBoid_vf206(ZBoid* this);     // RET
//
// sys = g_pSysInterface;                    // global POINTER, used unchecked
// if (sys->0x189C == 0) return 0;           // `xor eax,eax`: full EAX
// return this->0x121;                       // `mov eax,[ecx+0x121]`: full dword
//
// Global read: 0x006A8C64 (pointer, the test gives it a mock block). Verified in the function lab (tests/lab/ZBoid_vf206.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZBoid_vf206(void* self, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    if (h2::rd<uint32_t>(sys, 0x189C) == 0) return 0u;
    return h2::rd<uint32_t>(self, 0x121);
}

} // namespace h2::impl
