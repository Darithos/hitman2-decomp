// ZActor vtable slot 384 -- 0x004648E0 -- returns this->0x53B when the sysinterface flag at +0x189C is set, else 0.
//
//   uint32_t __thiscall ZActor_vf384(ZActor* this);         // RET; EAX = the unaligned dword at this+0x53B, or 0 (full EAX written on both paths)
//
// sys = [0x006A8C64];                                       // g_pSysInterface (a global POINTER; the original dereferences it unchecked: null would crash)
// return sys->0x189C ? this->0x53B : 0;
// Global read: 0x006A8C64 (pointer to the sysinterface object; the lab test gives it a mock block: Scene::globalPtr).
// Verified in the function lab (tests/lab/ZActor_vf384.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZActor_vf384(void* self, void* /*edx*/) {
    const void* const sys = h2::gp(0x006A8C64);
    if (h2::rd<uint32_t>(sys, 0x189C) != 0) return h2::rd<uint32_t>(self, 0x53B);
    return 0;
}

} // namespace h2::impl
