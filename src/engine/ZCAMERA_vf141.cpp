// ZCAMERA vtable slot 141 -- 0x00435430 -- if this->0x44 has bit 0x20 clear, mark the camera object at g_pSysInterface->0x170C and set bit 0x20 in this->0x44.
//
//   uint32_t __thiscall ZCAMERA_vf141(ZCAMERA* this, uint32_t entryEax);     // RET; the second parameter is the caller's EAX (see below)
//
// al = (byte)this->0x44;                              // `mov al,[ecx+0x44]`: ONLY AL is written
// if (al & 0x20) return (entryEax & 0xFFFFFF00) | al; // early ret: bits 8..31 are the caller's EAX
// cam = g_pSysInterface->0x170C;                      // full EAX
// if (cam != 0) *(uint8_t*)(cam + 0xFA) = 1;          // EAX unchanged by the store
// this->0x44 |= 0x20;
// return cam;                                         // EAX = cam (0 or the pointer)
//
// Global read: 0x006A8C64 (pointer; the null check on the camera pointer is in the original and is reproduced). Verified in the function lab (tests/lab/ZCAMERA_vf141.cpp).
// Not hooked into the game.
#include <cstdint>
#include "h2/globals.h"
#include "h2/mem.h"

namespace h2::impl {

uint32_t __fastcall ZCAMERA_vf141(void* self, uint32_t entryEax) {
    const uint8_t al = h2::rd<uint8_t>(self, 0x44);
    if ((al & 0x20u) != 0) return (entryEax & 0xFFFFFF00u) | al;
    const void* const sys = h2::gp(0x006A8C64);
    const uint32_t cam = h2::rd<uint32_t>(sys, 0x170C);
    if (cam != 0) h2::wr<uint8_t>(reinterpret_cast<void*>(static_cast<uintptr_t>(cam)), 0xFA, static_cast<uint8_t>(1));
    h2::wr<uint32_t>(self, 0x44, h2::rd<uint32_t>(self, 0x44) | 0x20u);
    return cam;
}

} // namespace h2::impl
