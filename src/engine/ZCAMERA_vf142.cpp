// ZCAMERA vtable slot 142 -- 0x00435460 -- if this->0x44 has bit 0x20 set, mark the camera object at g_pSysInterface->0x170C and clear bit 0x20 in this->0x44.
//
//   uint32_t __thiscall ZCAMERA_vf142(ZCAMERA* this, uint32_t entryEax);     // RET; the second parameter is the caller's EAX (see below)
//
// if ((byte)this->0x44 & 0x20) == 0 return entryEax;     // early ret: EAX is the caller's EAX
// cam = g_pSysInterface->0x170C;                          // full EAX
// if (cam != 0) *(uint8_t*)(cam + 0xFA) = 1;              // EAX unchanged by the store
// this->0x44 &= ~0x20;                                    // `and dword ptr [ecx+0x44],0xffffffdf`
// return cam;                                             // EAX = cam (0 or the pointer)
//
// Global read: 0x006A8C64 (pointer). Verified in the function lab (tests/lab/ZCAMERA_vf142.cpp). Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZCAMERA_vf142(void* self, uint32_t entryEax) {
    if ((h2::rd<uint8_t>(self, 0x44) & 0x20u) == 0) return entryEax;
    const void* const sys = h2::gp(0x006A8C64);
    const uint32_t cam = h2::rd<uint32_t>(sys, 0x170C);
    if (cam != 0) h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(cam)), 0xFA, static_cast<uint8_t>(1));
    h2::wr<uint32_t>(self, 0x44, h2::rd<uint32_t>(self, 0x44) & 0xFFFFFFDFu);
    return cam;
}

} // namespace h2::impl
